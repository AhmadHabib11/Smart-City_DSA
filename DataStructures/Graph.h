#pragma once
#include <iostream>
#include <string>
using namespace std;


// comments in this file are written in the context of transportation network (ahmad's work)


// this is a node in the linked list that represents a road
// Road
struct Edge {
    int to;   // destination // this is the stop bus is going to
    int weight;   // distance // this is the weight of the edge
    Edge* next; // pointer to the next node

    Edge(int dest, int w) {
        to = dest;
        weight = w;
        next = nullptr;
    }
};

// this graph class represents bus stops and roads
// nodes represent bus stops here
// edges represent roads connecting these stops
// weights represent the distance between these stops
class Graph {
private:
    int maxNodes;   // maxStops // max capacity of bus stops we can store
    int nodeCount;  // stopsCount // number of bus stops added

    
    Edge** adjList; // array of pointers to linked lists
	// adjList is an array where each index represents a bus stop(a pointer)
	// Each pointer(bus stop) points to the head of a linked list
	// a node in this linked list is the node we defined above containing destination and distance and next pointer
	// and that linked list contains all the roads(edges) from that bus stop to other bus stops

    
    // stopname
	string* nodeName;   // array to store bus stop names
   
	// arrays to store coordinates of bus stops
	// these coordinates are used to calculate distance between two stops
	float* latitude;    // north-south coordinate
	float* longitude;   // east-west coordinate

public:
    
    Graph(int capacity) {
        maxNodes = capacity;
        nodeCount = 0;

        
        adjList = new Edge * [maxNodes];
        nodeName = new string[maxNodes];
        latitude = new float[maxNodes];
        longitude = new float[maxNodes];

        for (int i = 0; i < maxNodes; i++) {
            adjList[i] = nullptr;
            nodeName[i] = "";
            latitude[i] = 0.0;
            longitude[i] = 0.0;
        }
    }

    // addStop
    int addNode(string name, float lat, float lon) {
        if (nodeCount >= maxNodes) {
            cout << "Cannot add more stops!" << endl;
            return -1;
        }

        nodeName[nodeCount] = name;
        latitude[nodeCount] = lat;
        longitude[nodeCount] = lon;

        nodeCount++;
        return nodeCount - 1; // return stop id
    }

    
    // addroad
    void addEdge(int from, int to, int weight) {
        if (from < 0 || to < 0 || from >= nodeCount || to >= nodeCount) {
            cout << "Invalid edge!" << endl;
            return;
        }

		// this is a two way road (undirected graph)
		// add "to" in "from"'s list
		Edge* n1 = new Edge(to, weight);    // to is the destination stop and weight is the distance to that stop
		// so basically we have made a road to the "to" stop with the given weight(distance)

		n1->next = adjList[from];   // now we link this new road to the existing list of roads from "from" stop

		adjList[from] = n1; // now we update the head of the list to this new road


        // add "from" in "to"'s list (undirected)
        Edge* n2 = new Edge(from, weight);
		// we have made a road to the "from" stop with the given weight(distance)

		n2->next = adjList[to]; // link this new road to the existing list of roads from "to" stop

		adjList[to] = n2;   // update head of the list to this new road
    }

    
    int getStopsCount() {
        return nodeCount;
    }

    
	// this function returns the head of the linked list of roads from the given bus stop
	// this gives all the roads starting from the given bus stop
    Edge* getAdjList(int node) {
        if (node < 0 || node >= nodeCount) return nullptr;
        return adjList[node];
    }

    
    string getName(int node) {
        return nodeName[node];
    }

    float getLat(int node) {
        return latitude[node];
    }

    float getLon(int node) {
        return longitude[node];
    }

    

    void printGraph() {
        cout << "\n=== City Graph (All Stops and Connections) ===" << endl;
        for (int i = 0; i < nodeCount; i++) {
            cout << "Stop " << i << " (" << nodeName[i] << "):" << endl;
            cout << "  Connected to: ";

            Edge* temp = adjList[i];
            if (temp == nullptr) {
                cout << "No connections" << endl;
            }
            else {
                while (temp != nullptr) {
                    cout << nodeName[temp->to] << " (" << temp->weight << "m)";
                    if (temp->next != nullptr) cout << ", ";
                    temp = temp->next;
                }
                cout << endl;
            }
        }
        cout << "==========================================\n" << endl;
    }

};

