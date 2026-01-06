#include "../Transport/TransportSystem.h"


// overall what is implemented here is a transport system with buses, bus routes, transport companies
// buses have routes made of linked lists of stops, passengers managed by circular queue, and route history managed by stack


// bus route struct implementation

// this is a node in the linked list that represents one stop in the bus route
// the linked list is made inside the bus class to represent the route of that bus
BusRoute::BusRoute(int id) {
	stopid = id;
	next = nullptr;
}
// this creates a single stop node in the bus route linkedlist



// bus class implementation

// this class represents a single bus with its route, passengers, and history
Bus::Bus() {
	busNumber = "";
	companyName = "";
	currStopid = -1;
	routehead = nullptr;
	routetail = nullptr;
	passengers = new CircularQueue(50); // max 50 passengers
	routehistory = new Stack(100); // max 100 stops in history
}

Bus::Bus(string busNum, string cmp, int crtstp) {
	busNumber = busNum;
	companyName = cmp;
	currStopid = crtstp;
	routehead = nullptr;
	routetail = nullptr;
	passengers = new CircularQueue(50); // max 50 passengers
	routehistory = new Stack(100); // max 100 stops in history
}

Bus::~Bus() {
	// delete route linked list
	BusRoute* curr = routehead;
	while (curr != nullptr) {
		BusRoute* temp = curr;
		curr = curr->next;
		delete temp;
	}
	// delete passengers queue
	delete passengers;
	// delete route history stack
	delete routehistory;
}

int Bus::getPassengerCount() {
	return passengers->size();
}

string Bus::getBusNumber() {
	return busNumber;
}

string Bus::getCompanyName() {
	return companyName;
}

int Bus::getCurrentStopid() {
	return currStopid;
}



// adds a stop to the bus route linked list
// it creates a new busroute node with the stopid
// if route is empty , it sets head and tail to new stop
// else it appends to the end and updates tail
// 
// function to add a stop to the bus route linked list
void Bus::addStoptoRoute(int stopid) {
	BusRoute* newStop = new BusRoute(stopid);

	if (routehead == nullptr) {
		routehead = newStop;
		routetail = newStop;
	}
	else {
		routetail->next = newStop;
		routetail = newStop;
	}
}

// adds a passenger to the circular queue
// creates a new string pointer with passenger name
// enqueue it (cast to void* since queue is generic)
void Bus::addpassenger(string passengername) {
	string* pname = new string(passengername);
	passengers->enqueue((void*)pname);	// since i made the data structures generic, i have to cast to void* here in order to store string*
}

// removes a passenger from the circular queue (fifo)
// dequeue from cricular queue
// cast back to string*
// return the name
string Bus::removepassenger() {
	void* val = passengers->dequeue();
	if (val == nullptr) {
		return "";
	}
	string* pname = (string*)val;	// cast back to string* since pname is a string*
	string name = *pname;

	delete pname;
	return name;
}

// moves bus to next stop and saves history
// save current stop to hstory stack (lifo)
// update current stop to next stop
void Bus::movetoNextStop(int nextstopid) {
	int* stopidptr = new int(currStopid);  // store current stop before moving
	routehistory->push((void*)stopidptr); // push current stop id to history stack, since stopidptr is int*, cast to void* to store in stack as stack is generic and uses void*

	currStopid = nextstopid; // update current stop 
}
// traversing the route linkedlist from head to tail
void Bus::printRoute(Graph& g) {
	cout << "Route: ";
	BusRoute* curr = routehead;
	while (curr != nullptr) {
		cout << g.getName(curr->stopid);
		if (curr->next != nullptr) {
			cout << " -> ";
		}
		curr = curr->next;
	}
	cout << endl;
}

// shows where the bus has been (recent first)
// pop all from history stack (this gives recent first) basically reverse order
// print each stop then
// push back to restore original stack
void Bus::printRouteHistory(Graph& g) {
	if (routehistory->isEmpty()) {
		cout << "No route history available." << endl;
		return;
	}
	cout << "Route History: (starting from recent) " << endl;

	Stack* temp = new Stack(100); // dynamic allocation for temporary stack

	// pop from routehistory and push to temp stack
	while (!routehistory->isEmpty()) {
		void* val = routehistory->pop();
		int* stopidptr = (int*)val; // cast back to int*
		cout << " -> " << g.getName(*stopidptr) << endl;
		temp->push(val); // push to temp stack
	}
	while (!temp->isEmpty()) {
		routehistory->push(temp->pop()); // push back to routehistory to restore original stack
	}

	delete temp;  // clean up dynamic allocation
}


// transport company class implementation
TransportCompany::TransportCompany() {
	companyName = "";
	buscount = 0;
}

TransportCompany::TransportCompany(string name) {
	companyName = name;
	buscount = 0;
}

string TransportCompany::getCompanyName() {
	return companyName;
}

int TransportCompany::getBusCount() {
	return buscount;
}

void TransportCompany::incrementBusCount() {
	buscount++;
}


// bus list struct implementation
// helper struct for storing all buses (needed for findnearestBus)

// it is a helper struct to storee all the busses in the system which is needed for nearest bus search
BusList::BusList(int cap) {
	capacity = cap;
	count = 0;
	buses = new Bus * [capacity];	// array of pointers to Bus objects
}

BusList::~BusList() {
	delete[] buses;
}

void BusList::addBus(Bus* bus) {
	if (count < capacity) {
		buses[count] = bus;
		count++;
	}
}


// transport system class implementation
TransportSystem::TransportSystem(int maxstops) {
	citygraph = new Graph(maxstops);	// graph of bus stops (nodes) and roads (edges)
	busTable = new ChainingHashTable(100);	// hash table to store buses with bus number as key. Hash: bus number -> Bus*
	companyTable = new ChainingHashTable(50);	// hash table to store transport companies with company name as key. Hash: company name -> TransportCompany*
	allBuses = new BusList(100);	// added to store all buses for nearest bus search
}

TransportSystem::~TransportSystem() {
	delete citygraph;
	delete busTable;
	delete companyTable;
	delete allBuses;
}

// company management

//register a new transport company
// search hash table tp check if company already exists
// if not then create new TransportCompany object
// inseert into hash table (key = company name)
void TransportSystem::regCompany(string name) {
	void* cmp = companyTable->search(name);	// search ftn from chaining hashtable class
	if (cmp != nullptr) {
		cout << "Company already registered!" << endl;
		return;
	}
	TransportCompany* newcompany = new TransportCompany(name);
	companyTable->insert(name, (void*)newcompany);	// insert ftn from chaining hashtable class
	// cast to void* since hashtable is generic

	cout << "Company " << name << " registered successfully." << endl;
}

//bus stop management
// graph related functions
// 
// adds a new bus stop to the city graph
// it calls graph's addnode ftn
// returns stopid
int TransportSystem::addBusStop(string stopname, float lat, float lon) {
	int stopid = citygraph->addNode(stopname, lat, lon);	// addNode ftn from graph class
	if (stopid != -1) {
		cout << "Bus stop " << stopname << " added with ID " << stopid << "." << endl;
	}
	return stopid;
}

// creates a road bw two stops
// by calling graph's addedge ftn with weight = distance
void TransportSystem::connectBusStops(int fromid, int toid, int distance) {
	citygraph->addEdge(fromid, toid, distance);	// addEdge ftn from graph class
	cout << "Connected stop " << fromid << " to stop " << toid << " with distance " << distance << "." << endl;
}

// bus management functions
// hash table and linked list related functions
// registers a new bus in the system
// it does this by checking if the bus number alr exists (hash table search)
// then check if company is registered (hash table search)
// if both checks pass, create new Bus object and insert into bus hash table
// insert into bus hash table (key = bus number)
// also add to allBuses list for nearest bus search
// increment bus count for the company
void TransportSystem::registerbus(string busno, string cmpname, int stopid) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	// we are checking if bus with same bus number already exists or not

	if (busptr != nullptr) {
		cout << "Bus with number " << busno << " already exists!" << endl;
		return;
	}

	void* cmptr = companyTable->search(cmpname);	// search ftn from chaining hashtable class
	// we are checking if the company is registered or not

	if (cmptr == nullptr) {
		cout << "Company " << cmpname << " is not registered!" << endl;
		return;
	}

	// create and register new bus
	Bus* newbus = new Bus(busno, cmpname, stopid);
	busTable->insert(busno, (void*)newbus);	// insert ftn from chaining hashtable class
	// cast to void* since hashtable is generic

	allBuses->addBus(newbus);  // add bus to allBuses list for nearest bus search

	TransportCompany* company = (TransportCompany*)cmptr;	// cast back to TransportCompany*
	company->incrementBusCount(); // properly increment bus count for the company

	cout << "Bus " << busno << " registered successfully under company " << cmpname << " at stop ID " << citygraph->getName(stopid) << "." << endl;
}

// adds a stop to a specific bus route
// by searching for bus in hash table
// call bus's addstoptoRoute ftn
void TransportSystem::addstoptoBusRoute(string busno, int stopid) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	if (busptr == nullptr) {
		cout << "Bus with number " << busno << " does not exist!" << endl;
		return;
	}
	Bus* bus = (Bus*)busptr;	// cast back to Bus*
	bus->addStoptoRoute(stopid);	// addStoptoRoute ftn from Bus class
	cout << "Added stop ID " << citygraph->getName(stopid) << " to route of bus " << busno << "." << endl;
}


void TransportSystem::showbusInfo(string busno) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	if (busptr == nullptr) {
		cout << "Bus with number " << busno << " does not exist!" << endl;
		return;
	}
	Bus* bus = (Bus*)busptr;	// cast back to Bus*
	cout << "Bus Number: " << bus->getBusNumber() << endl;
	cout << "Company Name: " << bus->getCompanyName() << endl;
	cout << "Current Stop: " << citygraph->getName(bus->getCurrentStopid()) << endl;
	cout << "Passengers: " << bus->getPassengerCount() << endl;
	bus->printRoute(*citygraph);	// printRoute ftn from Bus class
	bus->printRouteHistory(*citygraph); // printRouteHistory ftn from Bus class
}

// shortest path functions
// dijkstra related functions
// finds shortest route bw two stops using dijsktra algorithm
// calls dijkstra's findShortestPath ftn with graph, sourceid, destid
void TransportSystem::findshortestPath(int sourceid, int destid) {
	cout << "Finding shortest path using Dijkstra's algorithm " << endl;
	dijkstra.findShortestPath(*citygraph, sourceid, destid);	// use . instead of -> since dijkstra is not a pointer
}

// same as above but using stop names instead of ids
// by looping through all the stops to find ids mathcing names
// call findshortestPath with the found ids
void TransportSystem::findShortestpathbyName(string srcname, string destname) {
	int sourceid = -1;
	int destid = -1;
	// find stop ids by names
	for (int i = 0; i < citygraph->getStopsCount(); i++) {
		if (citygraph->getName(i) == srcname) {
			sourceid = i;
		}
		if (citygraph->getName(i) == destname) {
			destid = i;
		}
	}
	if (sourceid == -1 || destid == -1) {
		cout << "Invalid stop names!" << endl;
		return;
	}
	findshortestPath(sourceid, destid);
}

// passenger management functions
// using circular queue
// adds a passenger to a specific bus
// by searching for a bus in hash table
// call bus's addpassenger ftn
void TransportSystem::addpassengertoBus(string busno, string passengername) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	if (busptr == nullptr) {
		cout << "Bus with number " << busno << " does not exist!" << endl;
		return;
	}
	Bus* bus = (Bus*)busptr;	// cast back to Bus*
	bus->addpassenger(passengername);	// addpassenger ftn from Bus class
	cout << "Added passenger " << passengername << " to bus " << busno << "." << endl;
	cout << " queue (Total: " << bus->getPassengerCount() << " passengers)" << endl;
}

// removes first passenger from a specific bus
// by searching for bus and then calling bus's removepassenger ftn
void TransportSystem::removepassengerfromBus(string busno) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	if (busptr == nullptr) {
		cout << "Bus with number " << busno << " does not exist!" << endl;
		return;
	}
	Bus* bus = (Bus*)busptr;	// cast back to Bus*
	string passengername = bus->removepassenger();	// removepassenger ftn from Bus class
	if (passengername == "") {
		cout << "No passengers to remove from bus " << busno << "." << endl;
		return;
	}
	cout << "Removed passenger " << passengername << " from bus " << busno << "." << endl;
	cout << " queue (Total: " << bus->getPassengerCount() << " passengers)" << endl;
}

// bus tracking functions
// using stack
// moving a bus to a new stop
// by searching for a bus and calling bus's movetoNextStop ftn (which also saves history)
void TransportSystem::moveBus(string busno, int newstopid) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	if (busptr == nullptr) {
		cout << "Bus with number " << busno << " does not exist!" << endl;
		return;
	}

	Bus* bus = (Bus*)busptr;	// cast back to Bus*
	cout << "Bus " << busno << " moving from " << citygraph->getName(bus->getCurrentStopid()) << " to " << citygraph->getName(newstopid) << "." << endl;

	bus->movetoNextStop(newstopid);	// movetoNextStop ftn from Bus class
}


void TransportSystem::showbusHistory(string busno) {
	void* busptr = busTable->search(busno);	// search ftn from chaining hashtable class
	if (busptr == nullptr) {
		cout << "Bus with number " << busno << " does not exist!" << endl;
		return;
	}
	Bus* bus = (Bus*)busptr;	// cast back to Bus*
	cout << " History of bus " << busno << ": " << endl;
	bus->printRouteHistory(*citygraph); // printRouteHistory ftn from Bus class
}

void TransportSystem::displayAllStops() {
	cout << "City Bus Stops and Roads:" << endl;
	citygraph->printGraph();
}

void TransportSystem::displaycompanyinfo(string companyname) {
	void* cmptr = companyTable->search(companyname);	// search ftn from chaining hashtable class
	if (cmptr == nullptr) {
		cout << "Company " << companyname << " is not registered!" << endl;
		return;
	}
	TransportCompany* company = (TransportCompany*)cmptr;	// cast back to TransportCompany*
	cout << "Company Name: " << company->getCompanyName() << endl;
	cout << "Total Buses: " << company->getBusCount() << endl;
}

Graph* TransportSystem::getCityGraph() {
	return citygraph;
}

// finds which bus is closest to a passenger's location
// it does this by runing dijsktra from passenger's stop to all other stops
// loop through all the buses
// then check distance to each bus's current stop
// return bus with min distance
void TransportSystem::findnearestBus(int passengerstopid) {
	if (allBuses->count == 0) {
		cout << "No buses registered in the system!" << endl;
		return;
	}

	cout << "\nFinding nearest bus to stop '"
		<< citygraph->getName(passengerstopid) << "'..." << endl;

	int n = citygraph->getStopsCount();
	int* dist = new int[n];
	int* parent = new int[n];

	// Run Dijkstra from passenger location
	dijkstra.runDijkstra(*citygraph, passengerstopid, dist, parent);

	// Find bus with minimum distance
	int minDistance = 999999999;
	Bus* nearestBus = nullptr;

	for (int i = 0; i < allBuses->count; i++) {
		Bus* bus = allBuses->buses[i];
		int busStopID = bus->getCurrentStopid();

		if (dist[busStopID] < minDistance) {
			minDistance = dist[busStopID];
			nearestBus = bus;
		}
	}

	if (nearestBus == nullptr || minDistance == 999999999) {
		cout << "No reachable bus found!" << endl;
	}
	else {
		cout << "\n========================================" << endl;
		cout << "Nearest Bus Found!" << endl;
		cout << "Bus Number: " << nearestBus->getBusNumber() << endl;
		cout << "Company: " << nearestBus->getCompanyName() << endl;
		cout << "Current Location: " << citygraph->getName(nearestBus->getCurrentStopid()) << endl;
		cout << "Distance: " << minDistance << " meters" << endl;
		cout << "========================================\n" << endl;

		// Show path to nearest bus
		cout << "Path to nearest bus:" << endl;
		dijkstra.printPath(nearestBus->getCurrentStopid(), parent, *citygraph);
	}

	delete[] dist;
	delete[] parent;
}