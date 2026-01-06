#include "CSVReader.h"
#include "../dsa_project/DataStructures/ChainingHashTable.h"
#include "../dsa_project/Population/PopulationTree.h"
#include "../dsa_project/Education/EducationTree.h"
#include "../dsa_project/Population/Citizen.h"
#include <fstream>
#include <iostream>
using namespace std;

// This array stores the original CSV stop IDs (e.g., "Stop1") by index.
// The index is the internal stop ID used by the Graph.
string stopIDToName[100];
int stopIDCount = 0;

// Remove leading and trailing spaces and control characters from a string.
string trim(const string& str) {
    int first = -1;
    int last = -1;

    // find first non-space char
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
            first = i;
            break;
        }
    }
    if (first == -1) return "";

    // find last non-space char
    int len = 0;
    while (str[len] != '\0') len++;
    for (int i = len - 1; i >= 0; i--) {
        char c = str[i];
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
            last = i;
            break;
        }
    }

    // build trimmed string
    string result = "";
    for (int i = first; i <= last; i++) result += str[i];
    return result;
}

// Split a CSV line into fields, respecting quoted commas.
// Example: "a,\"b,c\",d" => a | b,c | d
static void splitCSV(const string& str, string result[], int& count) {
    count = 0;
    string current = "";
    bool inQuotes = false;

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];

        if (c == '"') {
            inQuotes = !inQuotes; // toggle quote state
        }
        else if (c == ',' && !inQuotes) {
            // end of a field
            result[count] = trim(current);
            count++;
            current = "";
        }
        else {
            current += c;
        }
    }

    // last field
    if (current != "") {
        result[count] = trim(current);
        count++;
    }
}

// Split text by a single character delimiter (no quotes support).
void split(const string& str, char delimiter, string result[], int& count) {
    count = 0;
    string current = "";

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == delimiter) {
            result[count] = trim(current);
            count++;
            current = "";
        }
        else {
            current += str[i];
        }
    }

    if (current != "") {
        result[count] = trim(current);
        count++;
    }
}

// Parse "lat,lon" into float latitude and longitude.
// If format is wrong, both come back as 0.0f.
void parseCoordinates(string coordStr, float& lat, float& lon) {
    coordStr = trim(coordStr);

    int commaPos = -1;
    for (int i = 0; coordStr[i] != '\0'; i++) {
        if (coordStr[i] == ',') { commaPos = i; break; }
    }
    if (commaPos == -1) { lat = 0.0f; lon = 0.0f; return; }

    string latStr = "";
    for (int i = 0; i < commaPos; i++) latStr += coordStr[i];
    latStr = trim(latStr);

    string lonStr = "";
    for (int i = commaPos + 1; coordStr[i] != '\0'; i++) lonStr += coordStr[i];
    lonStr = trim(lonStr);

    lat = stof(latStr);
    lon = stof(lonStr);
}

// Find internal stop index by the CSV stop ID string (e.g., "Stop12").
// Returns -1 if not found.
int findStopIDByStopID(Graph* graph, string stopIDStr) {
    for (int i = 0; i < stopIDCount; i++) {
        if (stopIDToName[i] == stopIDStr) return i;
    }
    return -1;
}

// Find internal stop index by the stop name shown in the graph.
// Returns -1 if not found.
int findStopIDByName(Graph* graph, string stopName) {
    for (int i = 0; i < graph->getStopsCount(); i++) {
        if (graph->getName(i) == stopName) return i;
    }
    return -1;
}

// Read bus stops from CSV and add them to TransportSystem.
// Also stores the mapping from internal stop index to CSV stop ID.
void loadStopsFromCSV(TransportSystem& ts, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int loadedCount = 0;

    // read each CSV line
    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; } // skip header
        if (line == "" || line == "\r") continue;       // skip empty lines

        string fields[3]; int count = 0;
        splitCSV(line, fields, count);

        // expected fields: stopID | name | "lat,lon"
        if (count >= 3) {
            string stopID = fields[0];
            string name = fields[1];
            string coordinates = fields[2];

            float lat, lon;
            parseCoordinates(coordinates, lat, lon);

            if (name != "") {
                int actualStopID = ts.addBusStop(name, lat, lon);
                // remember the CSV stop ID for this internal index
                stopIDToName[actualStopID] = stopID;
                stopIDCount++;
                loadedCount++;
            }
        }
    }

    file.close();
    cout << "Bus stops loaded: " << loadedCount << " total" << endl;
}

// Read routes from CSV and connect adjacent stops in the graph.
// Distance is a simple example value that increases along the route.
void connectStopsFromRoutes(TransportSystem& ts, Graph* graph, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int connectionCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[4]; int count = 0;
        splitCSV(line, fields, count);

        // fields: busNo | company | currentStop | route like "Stop1>Stop2>Stop3"
        if (count >= 4) {
            string route = fields[3];

            string stops[20]; int stopCount = 0;
            split(route, '>', stops, stopCount);

            for (int i = 0; i < stopCount - 1; i++) {
                int fromID = findStopIDByStopID(graph, stops[i]);
                int toID = findStopIDByStopID(graph, stops[i + 1]);

                if (fromID != -1 && toID != -1) {
                    int distance = 1000 + (i * 200);
                    ts.connectBusStops(fromID, toID, distance);
                    connectionCount++;
                }
            }
        }
    }

    file.close();
    cout << "Connected " << connectionCount << " stop pairs" << endl;
}

// Register bus companies (first pass), then buses (second pass).
// Uses the same CSV file twice: once for companies, then for buses.
void loadBusesFromCSV(TransportSystem& ts, Graph* graph, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int companyCount = 0;

    // pass 1: register companies
    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[4]; int count = 0;
        splitCSV(line, fields, count);

        if (count >= 2) {
            string company = fields[1];
            ts.regCompany(company);
            companyCount++;
        }
    }
    file.close();

    // pass 2: register buses
    file.open(filename);
    firstLine = true;
    int busCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[4]; int count = 0;
        splitCSV(line, fields, count);

        if (count >= 3) {
            string busNo = fields[0];
            string company = fields[1];
            string currentStop = fields[2];

            int stopID = findStopIDByStopID(graph, currentStop);
            if (stopID != -1) {
                ts.registerbus(busNo, company, stopID);
                busCount++;
            }
        }
    }

    file.close();
    cout << "Buses loaded: " << busCount << " total" << endl;
}

// Read route strings and add each stop to its bus route list.
void addBusRoutesFromCSV(TransportSystem& ts, Graph* graph, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int routeCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[4]; int count = 0;
        splitCSV(line, fields, count);

        if (count >= 4) {
            string busNo = fields[0];
            string route = fields[3];

            string stops[20]; int stopCount = 0;
            split(route, '>', stops, stopCount);

            // add each stop to the bus route in order
            for (int i = 0; i < stopCount; i++) {
                int stopID = findStopIDByStopID(graph, stops[i]);
                if (stopID != -1) ts.addstoptoBusRoute(busNo, stopID);
            }
            routeCount++;
        }
    }

    file.close();
    cout << "Routes added for " << routeCount << " buses" << endl;
}

// Read hospital rows and register them with basic coordinates.
// Coordinates are derived from the ID to keep the example simple.
void loadHospitalsFromCSV(MedicalSector& medical, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int hospitalCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[5]; int count = 0;
        splitCSV(line, fields, count);

        // fields: id | name | sector | beds | specialization
        if (count >= 5) {
            string id = fields[0];
            string name = fields[1];
            string sector = fields[2];
            int beds = stoi(fields[3]);
            string specialization = fields[4];

            float lat = 33.7f + (float)(stoi(id.substr(1)) % 10) / 100.0f;
            float lon = 73.0f + (float)(stoi(id.substr(1)) % 10) / 100.0f;

            medical.registerHospital(id, name, sector, beds, specialization, lat, lon);
            hospitalCount++;
        }
    }

    file.close();
    cout << "Hospitals loaded: " << hospitalCount << " total" << endl;
}

// Read pharmacy rows and add a default stock of medicines from the CSV.
void loadPharmaciesFromCSV(MedicalSector& medical, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int pharmacyCount = 0;
    int medicineCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[6]; int count = 0;
        splitCSV(line, fields, count);

        // fields: pharmacyID | pharmacyName | sector | medicineName | formula | price
        if (count >= 6) {
            string pharmacyID = fields[0];
            string pharmacyName = fields[1];
            string sector = fields[2];
            string medicineName = fields[3];
            string formula = fields[4];
            int price = stoi(fields[5]);

            float lat = 33.7f + (float)(stoi(pharmacyID.substr(1)) % 10) / 100.0f;
            float lon = 73.0f + (float)(stoi(pharmacyID.substr(1)) % 10) / 100.0f;

            medical.registerPharmacy(pharmacyID, pharmacyName, sector, lat, lon);
            medical.addMedicine(medicineName, formula, price, pharmacyID, 100);

            pharmacyCount++;
            medicineCount++;
        }
    }

    file.close();
    cout << "Pharmacies loaded: " << pharmacyCount << " total" << endl;
    cout << "Medicines loaded: " << medicineCount << " total" << endl;
}

// Read citizen rows and build the population tree with families and houses.
// Gender is inferred from the last digit of CNIC for this example.
void loadPopulationFromCSV(PopulationTree& population, ChainingHashTable& citizenIndex, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int citizenCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[7]; int count = 0;
        splitCSV(line, fields, count);

        // fields: cnic | name | age | sector | street | houseNo | occupation
        if (count >= 7) {
            string cnic = fields[0];
            string name = fields[1];
            int age = stoi(fields[2]);
            string sector = fields[3];
            string street = fields[4];
            string houseNo = fields[5];
            string occupation = fields[6];

            char genderDigit = cnic[cnic.length() - 1];
            string gender = ((genderDigit - '0') % 2 == 1) ? "M" : "F";

            Citizen* citizen = new Citizen(name, cnic, age, gender, occupation);
            citizenIndex.insert(cnic, citizen);

            // build tree structure if not already present
            population.addSector(sector);
            population.addStreet(sector, street);
            population.addHouse(sector, street, houseNo);

            string familyName = "Family-" + houseNo;
            population.addFamily(sector, street, houseNo, familyName);
            population.addIndividual(sector, street, houseNo, familyName, citizen);

            citizenCount++;
        }
    }

    file.close();
    cout << "Population loaded: " << citizenCount << " total" << endl;
}

// Read school rows, create a campus, and add classes per subject.
// Class names use "<subject> Class" at the campus found from the sector.
void loadSchoolsFromCSV(EducationTree& education, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }

    string line;
    bool firstLine = true;
    int schoolCount = 0;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (line == "" || line == "\r") continue;

        string fields[5]; int count = 0;
        splitCSV(line, fields, count);

        // fields: schoolID | name | sector | rating | subjects (comma separated)
        if (count >= 5) {
            string schoolID = fields[0];
            string name = fields[1];
            string sector = fields[2];
            float rating = stof(fields[3]);
            string subjects = fields[4];

            education.registerSchool(name, rating);

            // derive campus location and name from ID and sector
            float lat = 33.7f + (float)(schoolID[1] - '0') / 100.0f;
            float lon = 73.0f + (float)(schoolID[1] - '0') / 100.0f;
            string campusName = sector + " Campus";
            education.addCampus(name, campusName, lat, lon);

            // split subject list and create classes
            string subjectList[10]; int subjectCount = 0;
            split(subjects, ',', subjectList, subjectCount);

            for (int i = 0; i < subjectCount; i++) {
                string subject = subjectList[i];
                education.addClass(name, subject + " Class", campusName);
            }

            schoolCount++;
        }
    }

    file.close();
    cout << "Schools loaded: " << schoolCount << " total" << endl;
}