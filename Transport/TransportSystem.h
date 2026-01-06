#pragma once
#include <iostream>
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Graph.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\ChainingHashTable.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\CircularQueue.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Stack.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Dijkstra.h"
using namespace std;


struct BusRoute {
	int stopid;
	BusRoute* next;
	BusRoute(int id);
};

class Bus {
private:
	string busNumber;
	string companyName;
	int currStopid;
	BusRoute* routehead;
	BusRoute* routetail;
	CircularQueue* passengers;
	Stack* routehistory;

public:
	Bus();
	Bus(string busNum, string cmp, int crtstp);
	~Bus();

	int getPassengerCount();
	string getBusNumber();
	string getCompanyName();
	int getCurrentStopid();

	void addStoptoRoute(int stopid);
	void addpassenger(string passengername);
	string removepassenger();
	void movetoNextStop(int nextstopid);
	void printRoute(Graph& g);
	void printRouteHistory(Graph& g);
};

class TransportCompany {
private:
	string companyName;
	int buscount;

public:
	TransportCompany();
	TransportCompany(string name);

	string getCompanyName();
	int getBusCount();
	void incrementBusCount();
};

struct BusList {
	Bus** buses;
	int count;
	int capacity;

	BusList(int cap);
	~BusList();
	void addBus(Bus* bus);
};

class TransportSystem {
private:
	Graph* citygraph;
	ChainingHashTable* busTable;
	ChainingHashTable* companyTable;
	Dijkstra dijkstra;
	BusList* allBuses;

public:
	TransportSystem(int maxstops = 100);
	~TransportSystem();

	void regCompany(string name);
	int addBusStop(string stopname, float lat, float lon);
	void connectBusStops(int fromid, int toid, int distance);
	void registerbus(string busno, string cmpname, int stopid);
	void addstoptoBusRoute(string busno, int stopid);
	void showbusInfo(string busno);
	void findshortestPath(int sourceid, int destid);
	void findShortestpathbyName(string srcname, string destname);
	void addpassengertoBus(string busno, string passengername);
	void removepassengerfromBus(string busno);
	void moveBus(string busno, int newstopid);
	void showbusHistory(string busno);
	void displayAllStops();
	void displaycompanyinfo(string companyname);
	void findnearestBus(int passengerstopid);
	Graph* getCityGraph();
};