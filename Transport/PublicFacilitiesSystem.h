#pragma once
#include <iostream>
#include <string>
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Graph.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\ChainingHashTable.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Dijkstra.h"
using namespace std;


//ftn to get string length manually
int getStringLength(const string& str);

class Facility {
private:
	string facilityName;
	string facilityType;
	int graphNodeID;

public:
	Facility();
	Facility(string name, string type, int nodeID);

	string getFacilityName();
	string getFacilityType();
	int getGraphNodeID();
	void displayInfo();
};

struct FacilityList {
	Facility** facilities;
	int capacity;
	int count;

	FacilityList(int cap);
	~FacilityList();
	void addFacility(Facility* fac);
};

class PublicFacilitiesSystem {
private:
	Graph* citygraph;
	ChainingHashTable* facilityTable;
	FacilityList* allFacilities;
	Dijkstra dijkstra;

public:
	PublicFacilitiesSystem(Graph* graph);
	~PublicFacilitiesSystem();

	void addFacility(string fname, string ftype, float lat, float lon);
	void connectFacilitytoLocation(string fname, int locNodeID, int distance);
	void connectfacilitytoLocationbyName(string fname, string locname, int distance);
	void showFacilityInfo(string fname);
	void findNearestFacilitybyType(int userlocID, string searchtype);
	void findpathtoFacility(int userlocid, string fname);
	void listFacilitiesbyType(string srchtype);
	void listAllFacilities();
	Graph* getCityGraph();
};