#include "../Transport/PublicFacilitiesSystem.h"





// getting string length manually
int getStringLength(const string& str) {
	int len = 0;
	while (str[len] != '\0') {
		len++;
	}
	return len;
}


// facility class implementation
Facility::Facility() {
	facilityName = "";
	facilityType = "";
	graphNodeID = -1;
}

Facility::Facility(string name, string type, int nodeID) {
	facilityName = name;
	facilityType = type;
	graphNodeID = nodeID;
}

string Facility::getFacilityName() {
	return facilityName;
}

string Facility::getFacilityType() {
	return facilityType;
}

int Facility::getGraphNodeID() {
	return graphNodeID;
}

void Facility::displayInfo() {
	cout << "Facility Name: " << facilityName << ", Type: " << facilityType
		<< ", Located at Stop ID: " << graphNodeID << endl;
}


// facility list implementation
// struct
FacilityList::FacilityList(int cap) {
	capacity = cap;
	count = 0;
	facilities = new Facility * [capacity];
}

FacilityList::~FacilityList() {
	delete[] facilities;
}

// adding a new public faacility to the city
// it checks if fac alr exists (hash table search)
// then add facility as a new node in the city graph
// creates facility object with that node id
// then insert into hash table (key = facility name)
// also add to allFacilities list for nearest facility search
void FacilityList::addFacility(Facility* fac) {
	if (count < capacity) {
		facilities[count] = fac;
		count++;
	}
}


// public facilities system implementation

PublicFacilitiesSystem::PublicFacilitiesSystem(Graph* graph) {
	citygraph = graph;	// shared city-wide graph
	facilityTable = new ChainingHashTable(100);	// Hash: facility name -> Facility*
	allFacilities = new FacilityList(100);	// list of all facilities for searching
}

PublicFacilitiesSystem::~PublicFacilitiesSystem() {
	delete facilityTable;
	delete allFacilities;
}


// add a new facility
// // creates a road bw facility and another location
// search for fac in the hash table
// then get facility's graph node id
// then add edge in the graph bw facility node and location node
void PublicFacilitiesSystem::addFacility(string fname, string ftype, float lat, float lon) {
	void* fptr = facilityTable->search(fname);
	if (fptr != nullptr) {
		cout << "Facility " << fname << " already exists!" << endl;
		return;
	}

	// adding facility as a new node in the graph
	int nodeID = citygraph->addNode(fname, lat, lon);
	if (nodeID == -1) {
		cout << "Failed to add facility " << fname << " to the graph!" << endl;
		return;
	}

	Facility* newfac = new Facility(fname, ftype, nodeID);
	facilityTable->insert(fname, (void*)newfac);	// insert ftn from chaining hashtable class
	// cast to void* since hashtable is generic

	allFacilities->addFacility(newfac);

	cout << "Facility " << fname << " of type " << ftype << " added at Stop ID " << nodeID << "." << endl;
}

// connect facility to other locations
// creates a road bw facility and another location
// search for fac in the hash table
// then get facility's graph node id
// then add edge in the graph bw facility node and location node
void PublicFacilitiesSystem::connectFacilitytoLocation(string fname, int locNodeID, int distance) {
	void* fptr = facilityTable->search(fname);	// search ftn from chaining hashtable class
	if (fptr == nullptr) {
		cout << "Facility " << fname << " does not exist!" << endl;
		return;
	}
	Facility* fac = (Facility*)fptr;	// cast back to Facility*
	int facNodeID = fac->getGraphNodeID();
	citygraph->addEdge(facNodeID, locNodeID, distance);	// addEdge ftn from graph class

	cout << "Connected " << fname << " to node " << citygraph->getName(locNodeID) << " with distance " << distance << "." << endl;
}

// same as above but using location name instead of id
// by looping through all the graph nodes(stops) to find location matching name
// then calling the above function
void PublicFacilitiesSystem::connectfacilitytoLocationbyName(string fname, string locname, int distance) {

	int locNodeID = -1;
	// find location node id by name
	for (int i = 0; i < citygraph->getStopsCount(); i++) {
		if (citygraph->getName(i) == locname) {
			locNodeID = i;
			break;
		}
	}
	if (locNodeID == -1) {
		cout << "Location " << locname << " does not exist!" << endl;
		return;
	}
	connectFacilitytoLocation(fname, locNodeID, distance);
}

// facility info
// displays facility info given facility name
// search hash table for facility
// if found, display info
// use graph functions to get location name and coordinates
void PublicFacilitiesSystem::showFacilityInfo(string fname) {
	void* fptr = facilityTable->search(fname);	// search ftn from chaining hashtable class
	if (fptr == nullptr) {
		cout << "Facility " << fname << " does not exist!" << endl;
		return;
	}
	Facility* fac = (Facility*)fptr;	// cast back to Facility*
	fac->displayInfo();
	cout << "Location: " << citygraph->getName(fac->getGraphNodeID()) << endl;
	cout << "Coordinates: (" << citygraph->getLat(fac->getGraphNodeID()) << ", " << citygraph->getLon(fac->getGraphNodeID()) << ")" << endl;
}

// find nearest facility of given type from a location
// using Dijkstra
// finds the closes facility of a specific type from user's location
// by running dijsktra from user location to all the nodes (stops)
// then loop through all the facilities
// it does case insensitive comaparison to match facility type
// then track min distance facility of mathcing type
// then return nearest one with path
void PublicFacilitiesSystem::findNearestFacilitybyType(int userlocID, string searchtype) {
	cout << endl;
	cout << "Finding nearest facility of type '" << searchtype
		<< "' from location '" << citygraph->getName(userlocID) << "'..." << endl;
	if (allFacilities->count == 0) {
		cout << "No facilities registered in the system!" << endl;
		return;
	}

	// Run Dijkstra from user location
	int n = citygraph->getStopsCount();
	int* dist = new int[n];
	int* parent = new int[n];

	dijkstra.runDijkstra(*citygraph, userlocID, dist, parent);
	int minDistance = 999999999;
	Facility* nearestFacility = nullptr;

	for (int i = 0; i < allFacilities->count; i++) {
		Facility* fac = allFacilities->facilities[i];

		string ftype = fac->getFacilityType();

		// Manual case-insensitive comparison
		bool typeMatches = false;
		int len1 = getStringLength(ftype);
		int len2 = getStringLength(searchtype);

		if (len1 == len2) {
			typeMatches = true;
			for (int j = 0; j < len1; j++) {
				char c1 = ftype[j];
				char c2 = searchtype[j];

				if (c1 >= 'A' && c1 <= 'Z') c1 += 32; // to lowercase
				if (c2 >= 'A' && c2 <= 'Z') c2 += 32; // to lowercase

				if (c1 != c2) {
					typeMatches = false;
					break;
				}
			}
		}

		if (typeMatches) {
			int facNodeID = fac->getGraphNodeID();
			if (dist[facNodeID] < minDistance) {
				minDistance = dist[facNodeID];
				nearestFacility = fac;
			}
		}
	}

	if (nearestFacility == nullptr || minDistance == 999999999) {
		cout << "No " << searchtype << " facility found!" << endl;

	}
	else {
		cout << "Nearest " << searchtype << " facility found!" << endl;
		cout << "Name: " << nearestFacility->getFacilityName() << endl;
		cout << "Distance: " << minDistance << " meters" << endl;

		cout << "Path to facility: " << endl;
		dijkstra.printPath(nearestFacility->getGraphNodeID(), parent, *citygraph);
	}

	delete[] dist;
	delete[] parent;
}

// find path to specific facility
// finds shortest path to a specifity by name
// it searches hash table for facility
// then get facility's graph node id
// then run dijkstra from user location to facility node location
void PublicFacilitiesSystem::findpathtoFacility(int userlocid, string fname) {
	void* fptr = facilityTable->search(fname);	// search ftn from chaining hashtable class
	if (fptr == nullptr) {
		cout << "Facility " << fname << " does not exist!" << endl;
		return;
	}
	Facility* fac = (Facility*)fptr;	// cast back to Facility*
	cout << "Finding path to facility '" << fname
		<< "' from location '" << citygraph->getName(userlocid) << "'..." << endl;

	dijkstra.findShortestPath(*citygraph, userlocid, fac->getGraphNodeID());	// findShortestPath ftn from Dijkstra class
}

// list all facilities of a given type
// lists all facilities of a specific type
// by looping through all the facilities list
// it does case insensitive comaparison to match facility type
// then print matching ones
void PublicFacilitiesSystem::listFacilitiesbyType(string srchtype) {
	cout << "All " << srchtype << "s in the city" << endl;

	int count = 0;
	for (int i = 0; i < allFacilities->count; i++) {
		Facility* fac = allFacilities->facilities[i];
		string ftype = fac->getFacilityType();

		// Manual case-insensitive comparison
		bool typeMatches = false;
		int len1 = getStringLength(ftype);
		int len2 = getStringLength(srchtype);

		if (len1 == len2) {
			typeMatches = true;
			for (int j = 0; j < len1; j++) {
				char c1 = ftype[j];
				char c2 = srchtype[j];

				if (c1 >= 'A' && c1 <= 'Z') c1 += 32; // to lowercase
				if (c2 >= 'A' && c2 <= 'Z') c2 += 32; // to lowercase

				if (c1 != c2) {
					typeMatches = false;
					break;
				}
			}
		}

		if (typeMatches) {
			count++;
			cout << count << ". " << fac->getFacilityName() << " Node ID: " << fac->getGraphNodeID() << endl;
		}
	}

	if (count == 0) {
		cout << "No facilities of type " << srchtype << " found!" << endl;
	}
	else {
		cout << "Total " << count << " facilities of type " << srchtype << " found." << endl;
	}
}

// it lists every facility in the city
// by looping through all the facilities list
void PublicFacilitiesSystem::listAllFacilities() {
	cout << "All public facilities in the city:" << endl;

	if (allFacilities->count == 0) {
		cout << "No facilities registered in the system!" << endl;
		return;
	}
	else {
		for (int i = 0; i < allFacilities->count; i++) {
			Facility* fac = allFacilities->facilities[i];
			cout << i + 1 << ". " << fac->getFacilityName() << " (" << fac->getFacilityType() << ") Node ID: " << fac->getGraphNodeID() << endl;

		}
		cout << "Total " << allFacilities->count << " facilities." << endl;
	}
}

Graph* PublicFacilitiesSystem::getCityGraph() {
	return citygraph;
}