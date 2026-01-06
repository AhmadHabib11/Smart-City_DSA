#pragma once
#include <string>
#include "../dsa_project/Transport/TransportSystem.h"
#include "../dsa_project/Transport/PublicFacilitiesSystem.h"
#include "../dsa_project/Medical/MedicalSector.h"
#include "../dsa_project/Commercial/CommercialSector.h"
#include "../dsa_project/DataStructures/ChainingHashTable.h"
#include "../dsa_project/Population/PopulationTree.h"
#include "../dsa_project/Education/EducationTree.h"
#include "../dsa_project/DataStructures/Graph.h"

using namespace std;


// Text helpers for CSV processing
// trim: removes spaces at both ends
string trim(const string& str);
// split: splits by one delimiter (no quotes handling)
void split(const string& str, char delimiter, string result[], int& count);
// parseCoordinates: parse "lat,lon" into two floats
void parseCoordinates(string coordStr, float& lat, float& lon);

// Stop ID helpers used by transport routes
int findStopIDByStopID(Graph* graph, string stopIDStr);
int findStopIDByName(Graph* graph, string stopName);

// Transport CSV loaders
// loadStopsFromCSV: add stops and remember CSV IDs
void loadStopsFromCSV(TransportSystem& ts, const string& filename);
// connectStopsFromRoutes: connect adjacent stops from route strings
void connectStopsFromRoutes(TransportSystem& ts, Graph* graph, const string& filename);
// loadBusesFromCSV: first register companies, then buses
void loadBusesFromCSV(TransportSystem& ts, Graph* graph, const string& filename);
// addBusRoutesFromCSV: add stops to each bus route
void addBusRoutesFromCSV(TransportSystem& ts, Graph* graph, const string& filename);

// Medical CSV loaders
// loadHospitalsFromCSV: register hospitals and simple coordinates
void loadHospitalsFromCSV(MedicalSector& medical, const string& filename);
// loadPharmaciesFromCSV: register pharmacies and sample medicines
void loadPharmaciesFromCSV(MedicalSector& medical, const string& filename);

// Population and Education loaders
// loadPopulationFromCSV: build population tree and index citizens
void loadPopulationFromCSV(PopulationTree& population, ChainingHashTable& citizenIndex, const string& filename);
// loadSchoolsFromCSV: register schools, campuses and classes
void loadSchoolsFromCSV(EducationTree& education, const string& filename);