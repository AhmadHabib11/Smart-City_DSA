#include <iostream>
#include <string>
#include "../dsa_project/Transport/TransportSystem.h"
#include "../dsa_project/Transport/PublicFacilitiesSystem.h"
#include "../dsa_project/Medical/MedicalSector.h"
#include "../dsa_project/Commercial/CommercialSector.h"
#include "../dsa_project/DataStructures/ChainingHashTable.h"
#include "../dsa_project/Population/PopulationTree.h"
#include "../dsa_project/Education/EducationTree.h"
#include "CSVReader.h"

using namespace std;

// Show options for the main menu
void displayMainMenu();

// Show menus for each system
void medicalSectorMenu(MedicalSector& medical);
void commercialSectorMenu(CommercialSector& commercial);
void transportMenu(TransportSystem& ts);
void facilitiesMenu(PublicFacilitiesSystem& pfs);
void populationMenu(PopulationTree& population, ChainingHashTable& citizenIndex);
void educationMenu(EducationTree& education, ChainingHashTable& citizenIndex);

// Print high level statistics from all systems (now includes Education)
void displaySystemStatistics(TransportSystem& ts, MedicalSector& medical, CommercialSector& commercial, PopulationTree& population, EducationTree& education);

int main() {
    cout << "\n============================================" << endl;
    cout << "   SMART CITY - ISLAMABAD MANAGEMENT SYSTEM" << endl;
    cout << "============================================\n" << endl;

    // Set paths to CSV files (change these to your local paths)
    string basePath = "C:/Users/ahmed_nxwp15x/Desktop/Smart-City_DSA_Project/dsa_project/SmartCity_dataset/";
    string stopsFile = basePath + "stops.csv";
    string busesFile = basePath + "buses.csv";
    string hospitalsFile = basePath + "hospitals.csv";
    string pharmaciesFile = basePath + "pharmacies.csv";
    string populationFile = basePath + "population.csv";
    string schoolsFile = basePath + "schools.csv";

    // Shared data used across modules
    Graph cityGraph(200);             // city graph shared by transport and facilities
    ChainingHashTable citizenIndex(1000); // shared lookup for citizens

    cout << "Initializing city systems...\n" << endl;

    // Transport system setup
    TransportSystem ts(200);
    cout << "[1/6] Loading Transport System..." << endl;
    loadStopsFromCSV(ts, stopsFile);
    loadBusesFromCSV(ts, ts.getCityGraph(), busesFile);
    connectStopsFromRoutes(ts, ts.getCityGraph(), busesFile);
    addBusRoutesFromCSV(ts, ts.getCityGraph(), busesFile);

    // Public facilities (uses same graph)
    PublicFacilitiesSystem pfs(ts.getCityGraph());
    cout << "[2/6] Public Facilities System initialized" << endl;

    // Medical sector setup
    MedicalSector medical(100, 50, ts.getCityGraph(), 50);
    cout << "[3/6] Loading Medical Sector..." << endl;
    loadHospitalsFromCSV(medical, hospitalsFile);
    loadPharmaciesFromCSV(medical, pharmaciesFile);

    // Commercial sector setup
    CommercialSector commercial(17, ts.getCityGraph());
    cout << "[4/6] Commercial Sector initialized" << endl;

    // Population setup (uses shared citizen index)
    PopulationTree population(&citizenIndex);
    cout << "[5/6] Loading Population Data..." << endl;
    loadPopulationFromCSV(population, citizenIndex, populationFile);

    // Education setup (uses shared citizen index)
    EducationTree education(&citizenIndex);
    cout << "[6/6] Loading Education System..." << endl;
    loadSchoolsFromCSV(education, schoolsFile);

    cout << "\nOK All systems initialized successfully!" << endl;
    cout << " Ready for operation!\n" << endl;

    // Main loop reads user choice and opens the selected menu
    int choice;
    do {
        displayMainMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: transportMenu(ts); break;
        case 2: facilitiesMenu(pfs); break;
        case 3: medicalSectorMenu(medical); break;
        case 4: commercialSectorMenu(commercial); break;
        case 5: populationMenu(population, citizenIndex); break;
        case 6: educationMenu(education, citizenIndex); break;
        case 7: displaySystemStatistics(ts, medical, commercial, population, education); break;
        case 8: cityGraph.printGraph(); break;
        case 0:
            cout << "\n======================================" << endl;
            cout << "   Thank you for using Smart City!" << endl;
            cout << "======================================\n" << endl;
            break;
        default:
            cout << "\nInvalid choice. Please try again.\n" << endl;
        }
    } while (choice != 0);

    return 0;
}

// Print main menu text
void displayMainMenu() {
    cout << "\n=========================================" << endl;
    cout << "      ISLAMABAD SMART CITY - MAIN MENU    " << endl;
    cout << "==========================================" << endl;
    cout << " 1.    Transport Sector" << endl;
    cout << " 2.    Public Facilities" << endl;
    cout << " 3.    Medical Sector" << endl;
    cout << " 4.    Commercial Sector (Malls)" << endl;
    cout << " 5.    Population & Census" << endl;
    cout << " 6.    Education System" << endl;
    cout << " 7.    Display All Statistics" << endl;
    cout << " 0.    Exit System" << endl;
    cout << "===========================================" << endl;
}

// Transport sector actions
void transportMenu(TransportSystem& ts) {
    int choice;
    string busNo, passengerName, stopName1, stopName2, companyName;
    int stopID1, stopID2, passengerStopID;

    do {
        cout << "\n========== TRANSPORT SECTOR MENU ==========" << endl;
        cout << "1. Show All Locations" << endl;
        cout << "2. Show Bus Information" << endl;
        cout << "3. Show Company Information" << endl;
        cout << "4. Add Passenger to Bus" << endl;
        cout << "5. Remove Passenger from Bus" << endl;
        cout << "6. Move Bus" << endl;
        cout << "7. Show Bus History" << endl;
        cout << "8. Find Shortest Path (by IDs)" << endl;
        cout << "9. Find Shortest Path (by Names)" << endl;
        cout << "10. Find Nearest Bus" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "===========================================" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: ts.displayAllStops(); break;                              // list all stops
        case 2:
            cout << "Bus number: "; getline(cin, busNo);
            ts.showbusInfo(busNo);                                        // show one bus details
            break;
        case 3:
            cout << "Company name: "; getline(cin, companyName);
            ts.displaycompanyinfo(companyName);                           // show company info
            break;
        case 4:
            cout << "Bus number: "; getline(cin, busNo);
            cout << "Passenger name: "; getline(cin, passengerName);
            ts.addpassengertoBus(busNo, passengerName);                   // add passenger to bus
            break;
        case 5:
            cout << "Bus number: "; getline(cin, busNo);
            ts.removepassengerfromBus(busNo);                             // remove one passenger
            break;
        case 6:
            cout << "Bus number: "; getline(cin, busNo);
            cout << "New stop ID: "; cin >> stopID1;
            ts.moveBus(busNo, stopID1);                                   // move bus to stop
            break;
        case 7:
            cout << "Bus number: "; getline(cin, busNo);
            ts.showbusHistory(busNo);                                     // show visited stops
            break;
        case 8:
            cout << "Source stop ID: "; cin >> stopID1;
            cout << "Destination stop ID: "; cin >> stopID2;
            ts.findshortestPath(stopID1, stopID2);                        // path by IDs
            break;
        case 9:
            cout << "Source stop name: "; getline(cin, stopName1);
            cout << "Destination stop name: "; getline(cin, stopName2);
            ts.findShortestpathbyName(stopName1, stopName2);              // path by names
            break;
        case 10:
            cout << "Your stop ID: "; cin >> passengerStopID;
            ts.findnearestBus(passengerStopID);                           // nearest bus to stop
            break;
        case 0:
            cout << "Returning to main menu...\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

// Public facilities actions
void facilitiesMenu(PublicFacilitiesSystem& pfs) {
    int choice;
    string facilityName, facilityType, locationName;
    int stopID, distance;
    float lat, lon;

    do {
        cout << "\n========== PUBLIC FACILITIES MENU ==========" << endl;
        cout << "1. Add Facility" << endl;
        cout << "2. Connect Facility to Location" << endl;
        cout << "3. Show Facility Info" << endl;
        cout << "4. Find Nearest Facility by Type" << endl;
        cout << "5. Find Path to Facility" << endl;
        cout << "6. List Facilities by Type" << endl;
        cout << "7. List All Facilities" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "===========================================" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Facility name: "; getline(cin, facilityName);
            cout << "Type (Mosque/Park/Water Cooler): "; getline(cin, facilityType);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            pfs.addFacility(facilityName, facilityType, lat, lon);
            break;
        case 2:
            cout << "Facility name: "; getline(cin, facilityName);
            cout << "Location name: "; getline(cin, locationName);
            cout << "Distance (meters): "; cin >> distance;
            pfs.connectfacilitytoLocationbyName(facilityName, locationName, distance);
            break;
        case 3:
            cout << "Facility name: "; getline(cin, facilityName);
            pfs.showFacilityInfo(facilityName);
            break;
        case 4:
            cout << "Your location ID: "; cin >> stopID;
            cin.ignore();
            cout << "Facility type: "; getline(cin, facilityType);
            pfs.findNearestFacilitybyType(stopID, facilityType);
            break;
        case 5:
            cout << "Your location ID: "; cin >> stopID;
            cin.ignore();
            cout << "Facility name: "; getline(cin, facilityName);
            pfs.findpathtoFacility(stopID, facilityName);
            break;
        case 6:
            cout << "Facility type: "; getline(cin, facilityType);
            pfs.listFacilitiesbyType(facilityType);
            break;
        case 7:
            pfs.listAllFacilities();
            break;
        case 0:
            cout << "Returning to main menu...\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

// Medical sector actions
void medicalSectorMenu(MedicalSector& medical) {
    int choice;
    do {
        cout << "\n========== MEDICAL SECTOR MENU ==========" << endl;
        cout << "1. Register Hospital" << endl;
        cout << "2. Register Doctor" << endl;
        cout << "3. Register Patient" << endl;
        cout << "4. Discharge Patient" << endl;
        cout << "5. Register Pharmacy" << endl;
        cout << "6. Add Medicine" << endl;
        cout << "7. Search Medicine by Name" << endl;
        cout << "8. Search Medicine by Formula" << endl;
        cout << "9. Display Emergency Bed Status" << endl;
        cout << "10. Display All Hospitals" << endl;
        cout << "11. Find Nearest Hospital" << endl;
        cout << "12. Display Statistics" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "==========================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        string id, name, sector, specialization, phone, disease, formula;
        int beds, age, price, stock;
        float lat, lon;
        bool emergency;
        char emergencyChoice;

        switch (choice) {
        case 1:
            cout << "\n--- Register Hospital ---" << endl;
            cout << "Hospital ID: "; getline(cin, id);
            cout << "Name: "; getline(cin, name);
            cout << "Sector: "; getline(cin, sector);
            cout << "Total Beds: "; cin >> beds;
            cin.ignore();
            cout << "Specialization: "; getline(cin, specialization);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            cin.ignore();
            medical.registerHospital(id, name, sector, beds, specialization, lat, lon);
            break;
        case 2:
            cout << "\n--- Register Doctor ---" << endl;
            cout << "Doctor ID: "; getline(cin, id);
            cout << "Name: "; getline(cin, name);
            cout << "Specialization: "; getline(cin, specialization);
            cout << "Hospital ID: "; getline(cin, sector);
            cout << "Phone: "; getline(cin, phone);
            medical.registerDoctor(id, name, specialization, sector, phone);
            break;
        case 3:
            cout << "\n--- Register Patient ---" << endl;
            cout << "Patient ID: "; getline(cin, id);
            cout << "Name: "; getline(cin, name);
            cout << "Age: "; cin >> age;
            cin.ignore();
            cout << "Disease: "; getline(cin, disease);
            cout << "Hospital ID: "; getline(cin, sector);
            cout << "Is Emergency? (y/n): "; cin >> emergencyChoice;
            cin.ignore();
            emergency = (emergencyChoice == 'y' || emergencyChoice == 'Y');
            medical.registerPatient(id, name, age, disease, sector, emergency);
            break;
        case 4:
            cout << "\n--- Discharge Patient ---" << endl;
            cout << "Patient ID: "; getline(cin, id);
            medical.dischargePatient(id);
            break;
        case 5:
            cout << "\n--- Register Pharmacy ---" << endl;
            cout << "Pharmacy ID: "; getline(cin, id);
            cout << "Name: "; getline(cin, name);
            cout << "Sector: "; getline(cin, sector);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            cin.ignore();
            medical.registerPharmacy(id, name, sector, lat, lon);
            break;
        case 6:
            cout << "\n--- Add Medicine ---" << endl;
            cout << "Medicine Name: "; getline(cin, name);
            cout << "Formula: "; getline(cin, formula);
            cout << "Price (Rs): "; cin >> price;
            cin.ignore();
            cout << "Pharmacy ID: "; getline(cin, id);
            cout << "Stock Quantity: "; cin >> stock;
            cin.ignore();
            medical.addMedicine(name, formula, price, id, stock);
            break;
        case 7:
            cout << "\n--- Search Medicine by Name ---" << endl;
            cout << "Medicine Name: "; getline(cin, name);
            medical.searchMedicineByName(name);
            break;
        case 8:
            cout << "\n--- Search Medicine by Formula ---" << endl;
            cout << "Formula: "; getline(cin, formula);
            medical.searchMedicineByFormula(formula);
            break;
        case 9:
            medical.displayEmergencyBedStatus();
            break;
        case 10:
            medical.displayAllHospitals();
            break;
        case 11:
            cout << "\n--- Find Nearest Hospital ---" << endl;
            cout << "Your Latitude: "; cin >> lat;
            cout << "Your Longitude: "; cin >> lon;
            cin.ignore();
            medical.findNearestHospital(lat, lon);
            break;
        case 12:
            medical.displayStatistics();
            break;
        case 0:
            cout << "Returning to main menu...\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

// Commercial sector actions
void commercialSectorMenu(CommercialSector& commercial) {
    int choice;
    do {
        cout << "\n========== COMMERCIAL SECTOR MENU ==========" << endl;
        cout << "1. Register Mall" << endl;
        cout << "2. Add Product" << endl;
        cout << "3. Search Product by ID" << endl;
        cout << "4. Search Products by Category" << endl;
        cout << "5. Buy Product" << endl;
        cout << "6. Restock Product" << endl;
        cout << "7. Find Nearest Mall" << endl;
        cout << "8. Find Malls in Sector" << endl;
        cout << "9. Find Malls with Parking" << endl;
        cout << "10. Find Malls with Food Court" << endl;
        cout << "11. Display All Malls" << endl;
        cout << "12. Display All Products" << endl;
        cout << "13. Display Category Summary" << endl;
        cout << "14. Display Statistics" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "============================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        string id, name, sector, category, brand;
        int shops, price, stock, quantity;
        float lat, lon;
        bool parking, foodCourt;
        char parkingChoice, foodCourtChoice;

        switch (choice) {
        case 1:
            cout << "\n--- Register Mall ---" << endl;
            cout << "Mall ID: "; getline(cin, id);
            cout << "Name: "; getline(cin, name);
            cout << "Sector: "; getline(cin, sector);
            cout << "Number of Shops: "; cin >> shops;
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            cout << "Has Parking? (y/n): "; cin >> parkingChoice;
            cout << "Has Food Court? (y/n): "; cin >> foodCourtChoice;
            cin.ignore();
            parking = (parkingChoice == 'y' || parkingChoice == 'Y');
            foodCourt = (foodCourtChoice == 'y' || foodCourtChoice == 'Y');
            commercial.registerMall(id, name, sector, shops, lat, lon, parking, foodCourt);
            break;
        case 2:
            cout << "\n--- Add Product ---" << endl;
            cout << "Product ID: "; getline(cin, id);
            cout << "Name: "; getline(cin, name);
            cout << "Category: "; getline(cin, category);
            cout << "Price (Rs): "; cin >> price;
            cin.ignore();
            cout << "Mall ID: "; getline(cin, sector);
            cout << "Stock Quantity: "; cin >> stock;
            cin.ignore();
            cout << "Brand (optional): "; getline(cin, brand);
            commercial.addProduct(id, name, category, price, sector, stock, brand);
            break;
        case 3:
            cout << "\n--- Search Product ---" << endl;
            cout << "Product ID: "; getline(cin, id);
            commercial.searchProductByName(id);
            break;
        case 4:
            cout << "\n--- Search by Category ---" << endl;
            cout << "Category: "; getline(cin, category);
            commercial.searchProductsByCategory(category);
            break;
        case 5:
            cout << "\n--- Buy Product ---" << endl;
            cout << "Product ID: "; getline(cin, id);
            cout << "Quantity: "; cin >> quantity;
            cin.ignore();
            commercial.buyProduct(id, quantity);
            break;
        case 6:
            cout << "\n--- Restock Product ---" << endl;
            cout << "Product ID: "; getline(cin, id);
            cout << "Quantity to Add: "; cin >> quantity;
            cin.ignore();
            commercial.restockProduct(id, quantity);
            break;
        case 7:
            cout << "\n--- Find Nearest Mall ---" << endl;
            cout << "Your Latitude: "; cin >> lat;
            cout << "Your Longitude: "; cin >> lon;
            cin.ignore();
            commercial.findNearestMall(lat, lon);
            break;
        case 8:
            cout << "\n--- Find Malls in Sector ---" << endl;
            cout << "Sector: "; getline(cin, sector);
            commercial.findMallsInSector(sector);
            break;
        case 9:
            commercial.findMallsWithParking();
            break;
        case 10:
            commercial.findMallsWithFoodCourt();
            break;
        case 11:
            commercial.displayAllMalls();
            break;
        case 12:
            commercial.displayAllProducts();
            break;
        case 13:
            commercial.displayCategorySummary();
            break;
        case 14:
            commercial.displayStatistics();
            break;
        case 0:
            cout << "Returning to main menu...\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

// Validate CNIC in form "xxxxx-xxxxxxx-x"
static bool isValidCNIC(const std::string& cnic) {
    if (cnic.size() != 15) return false;
    // positions: 0..4 digits, 5 '-', 6..12 digits, 13 '-', 14 digit
    for (int i = 0; i < 5; ++i) if (cnic[i] < '0' || cnic[i] > '9') return false;
    if (cnic[5] != '-') return false;
    for (int i = 6; i <= 12; ++i) if (cnic[i] < '0' || cnic[i] > '9') return false;
    if (cnic[13] != '-') return false;
    if (cnic[14] < '0' || cnic[14] > '9') return false;
    return true;
}

// Population actions
void populationMenu(PopulationTree& population, ChainingHashTable& citizenIndex) {
    int choice;
    string cnic, name, sector, street, houseNo, familyName, occupation, gender;
    int age;

    do {
        cout << "\n========== POPULATION & CENSUS MENU ==========" << endl;
        cout << "1. Add Sector" << endl;
        cout << "2. Add Street" << endl;
        cout << "3. Add House" << endl;
        cout << "4. Add Family" << endl;
        cout << "5. Add Individual" << endl;
        cout << "6. Search Citizen by CNIC" << endl;
        cout << "7. Print Population Tree" << endl;
        cout << "8. Age Distribution Report" << endl;
        cout << "9. Occupation Summary" << endl;
        cout << "10. Gender Ratio Report" << endl;
        cout << "11. Population Density Report" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "==============================================" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Sector name: "; getline(cin, sector);
            population.addSector(sector);
            break;
        case 2:
            cout << "Sector name: "; getline(cin, sector);
            cout << "Street name: "; getline(cin, street);
            population.addStreet(sector, street);
            break;
        case 3:
            cout << "Sector name: "; getline(cin, sector);
            cout << "Street name: "; getline(cin, street);
            cout << "House number: "; getline(cin, houseNo);
            population.addHouse(sector, street, houseNo);
            break;
        case 4:
            cout << "Sector name: "; getline(cin, sector);
            cout << "Street name: "; getline(cin, street);
            cout << "House number: "; getline(cin, houseNo);
            cout << "Family name: "; getline(cin, familyName);
            population.addFamily(sector, street, houseNo, familyName);
            break;
        case 5: {
            cout << "Sector name: "; getline(cin, sector);
            cout << "Street name: "; getline(cin, street);
            cout << "House number: "; getline(cin, houseNo);
            cout << "Family name: "; getline(cin, familyName);
            cout << "Citizen Name: "; getline(cin, name);

            // Enforce CNIC format before registration
            cout << "CNIC (xxxxx-xxxxxxx-x): "; getline(cin, cnic);
            if (!isValidCNIC(cnic)) {
                cout << "Invalid CNIC format. Use xxxxx-xxxxxxx-x." << endl;
                break;
            }

            cout << "Age: "; cin >> age; cin.ignore();
            cout << "Gender (M/F): "; getline(cin, gender);
            cout << "Occupation: "; getline(cin, occupation);

            Citizen* citizen = new Citizen(name, cnic, age, gender, occupation);
            citizenIndex.insert(cnic, citizen);
            population.addIndividual(sector, street, houseNo, familyName, citizen);
            cout << "Citizen added." << endl;
            break;
        }
        case 6: {
            // Enforce CNIC format for search too
            cout << "CNIC (xxxxx-xxxxxxx-x): "; getline(cin, cnic);
            if (!isValidCNIC(cnic)) {
                cout << "Invalid CNIC format. Use xxxxx-xxxxxxx-x." << endl;
                break;
            }
            Citizen* found = (Citizen*)citizenIndex.search(cnic);
            if (found) {
                cout << "\nOK Citizen Found:" << endl;
                cout << "Name: " << found->name << endl;
                cout << "Age: " << found->age << endl;
                cout << "Gender: " << found->gender << endl;
                cout << "Occupation: " << found->occupation << endl;
            }
            else {
                cout << "Citizen not found." << endl;
            }
            break;
        }
        case 7:
            population.printAll();                             // print full population tree
            break;
        case 8:
            population.reportAgeDistribution();               // age grouping report
            break;
        case 9:
            population.reportOccupationSummary();             // job summary report
            break;
        case 10:
            population.reportGenderRatio();                   // gender ratio report
            break;
        case 11:
            population.reportPopulationDensity();             // density per area
            break;
        case 0:
            cout << "Returning to main menu...\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

// Education actions
void educationMenu(EducationTree& education, ChainingHashTable& citizenIndex) {
    int choice;
    std::string schoolName, campusName, className, subject, cnic;
    float lat = 0.0f, lon = 0.0f;
    float rating = 0.0f;
    int k = 0;

    // Helper to clear the rest of the input line
    auto flushLine = []() {
        while (std::cin.good() && std::cin.peek() != '\n') std::cin.get();
        if (std::cin.peek() == '\n') std::cin.get();
        };

    // Split comma-separated subjects into an array (max 20)
    auto splitCSVSubjects = [](const std::string& line, std::string out[], int maxOut) {
        int count = 0;
        std::string cur;
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (c == ',') {
                size_t b = 0, e = cur.size();
                while (b < e && (cur[b] == ' ' || cur[b] == '\t' || cur[b] == '\r' || cur[b] == '\n')) ++b;
                while (e > b && (cur[e - 1] == ' ' || cur[e - 1] == '\t' || cur[e - 1] == '\r' || cur[e - 1] == '\n')) --e;
                if (count < maxOut) out[count++] = cur.substr(b, e - b);
                cur.clear();
            }
            else {
                cur += c;
            }
        }
        if (!cur.empty() && count < maxOut) {
            size_t b = 0, e = cur.size();
            while (b < e && (cur[b] == ' ' || cur[b] == '\t' || cur[b] == '\r' || cur[b] == '\n')) ++b;
            while (e > b && (cur[e - 1] == ' ' || cur[e - 1] == '\t' || cur[e - 1] == '\r' || cur[e - 1] == '\n')) --e;
            out[count++] = cur.substr(b, e - b);
        }
        return count;
        };

    do {
        cout << "\n========== EDUCATION SYSTEM MENU ==========" << endl;
        cout << "1. Register School" << endl;
        cout << "2. Add Campus" << endl;
        cout << "3. Add Class" << endl;
        cout << "4. Register Student (by CNIC)" << endl;
        cout << "5. Register Faculty (by CNIC)" << endl;
        cout << "6. Print Education Tree" << endl;
        cout << "7. Search Schools by Subject" << endl;
        cout << "8. Find Nearest School" << endl;
        cout << "9. Show Top K Schools" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "===========================================" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "School name: "; getline(cin, schoolName);
            cout << "Rating (0-5): ";
            while (true) {
                if (std::cin >> rating) {
                    if (rating < 0.0f) rating = 0.0f;
                    else if (rating > 5.0f) rating = 5.0f;
                    break;
                }
                else {
                    std::cin.clear();
                    flushLine();
                    std::cout << "Enter a number (0-5): ";
                }
            }
            flushLine();
            education.registerSchool(schoolName, rating);
            break;
        case 2:
            cout << "School name: "; getline(cin, schoolName);
            cout << "Campus name: "; getline(cin, campusName);
            cout << "Latitude: "; cin >> lat;
            cout << "Longitude: "; cin >> lon;
            education.addCampus(schoolName, campusName, lat, lon);
            break;
        case 3:
            cout << "School name: "; getline(cin, schoolName);
            cout << "Class name: "; getline(cin, className);
            cout << "Campus name: "; getline(cin, campusName);
            education.addClass(schoolName, className, campusName);
            break;
        case 4: {
            cout << "School name: "; getline(cin, schoolName);
            cout << "Class name: "; getline(cin, className);
            cout << "Campus name: "; getline(cin, campusName);
            cout << "Student CNIC: "; getline(cin, cnic);

            Citizen* student = (Citizen*)citizenIndex.search(cnic);
            if (!student) {
                cout << "Citizen not found. Register in Population first." << endl;
                break;
            }

            if (education.registerStudent(schoolName, className, campusName, student)) {
                cout << "Student registered in class." << endl;
            }
            else {
                cout << "Failed to register student. Check school, class, and campus names." << endl;
            }
            break;
        }
        case 5: {
            cout << "School name: "; getline(cin, schoolName);
            cout << "Campus name: "; getline(cin, campusName);
            cout << "Faculty CNIC: "; getline(cin, cnic);

            Citizen* faculty = (Citizen*)citizenIndex.search(cnic);
            if (!faculty) {
                cout << "Citizen not found. Register in Population first." << endl;
                break;
            }

            cout << "Subjects (comma separated): ";
            std::string subjLine; getline(cin, subjLine);
            std::string subjArr[20];
            int subjCount = splitCSVSubjects(subjLine, subjArr, 20);
            if (subjCount == 0) {
                cout << "No subjects entered." << endl;
                break;
            }

            if (education.registerFaculty(schoolName, faculty, subjArr, subjCount, campusName)) {
                cout << "Faculty registered." << endl;
            }
            else {
                cout << "Failed to register faculty. Check school and campus names." << endl;
            }
            break;
        }
        case 6:
            education.printAll();
            break;
        case 7:
            cout << "Subject name: "; getline(cin, subject);
            education.searchSchoolsBySubjectPrint(subject);
            break;
        case 8:
            cout << "Your Latitude: "; cin >> lat;
            cout << "Your Longitude: "; cin >> lon;
            cout << "\nNearest School: " << education.findNearestSchool(lat, lon) << endl;
            break;
        case 9:
            cout << "Number of top schools to show: "; cin >> k;
            education.printTopKSchools(k);
            break;
        case 0:
            cout << "Returning to main menu...\n" << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);
}

// Print high level statistics (added Education section)
void displaySystemStatistics(TransportSystem& ts, MedicalSector& medical, CommercialSector& commercial, PopulationTree& population, EducationTree& education) {
    cout << "\n========================================" << endl;
    cout << "       SMART CITY SYSTEM STATISTICS      " << endl;
    cout << "=========================================\n" << endl;

    cout << "========== TRANSPORT SECTOR ==========" << endl;
    ts.displayAllStops();

    cout << "\n========== MEDICAL SECTOR ==========" << endl;
    medical.displayStatistics();

    cout << "\n========== COMMERCIAL SECTOR ==========" << endl;
    commercial.displayStatistics();

    cout << "\n========== POPULATION REPORTS ==========" << endl;
    population.reportAgeDistribution();
    population.reportOccupationSummary();
    population.reportGenderRatio();
    population.reportPopulationDensity();

    cout << "\n========== EDUCATION SECTOR ==========" << endl;
    education.printAll();
}