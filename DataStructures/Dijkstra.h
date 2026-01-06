#pragma once
#include <iostream>
using namespace std;
#include "Graph.h"
#include "MinHeap.h"


// we are setting all the distances to a infinity (represented by 999999999 in the code)
// after this we try to find shorter paths to each node from the source using relaxation
// we use a minheap to always get the node with the smallest distance efficiently
// then we explore all the edges from that node and try to relax them
// if we find a shorter path to a node, we update its distance and parent
// and insert it into the minheap for further exploration
// we repeat this until all nodes are processed
// at the end we have the shortest distances and paths from source to all nodes

// dist[] contains shortest distances from source to each node
// parent[] contains the previous node in the shortest path for each node (basically it remembers the path)
// minheap (priority queue) is used to efficiently get the next node with the smallest distance to process
// visited[] keeps track of which nodes have been finalized (shortest distance found)



class Dijkstra {
public:
    // -----------------------------------------------------
    // Runs Dijkstra from a starting node
    // dist[]   -> stores shortest distance to each node
    // parent[] -> stores path (to reconstruct)
    // -----------------------------------------------------
    void runDijkstra(Graph& g, int source, int* dist, int* parent) {
        int n = g.getStopsCount();  // Total number of stops

        // Initialize all distances to a very large number
        for (int i = 0; i < n; i++) {
            dist[i] = 999999999;
            parent[i] = -1;
        }

        // Distance to source is 0
        dist[source] = 0;

        // MinHeap stores (distance, stopID)
        MinHeap pq(n * 10); // larger capacity for multiple insertions
        pq.insertKey(0, source);  // key=distance(0), value=source

        // Dynamic allocation for visited array
        bool* visited = new bool[n];
        for (int i = 0; i < n; i++)
            visited[i] = false;

        // -----------------------------------------
        //           MAIN DIJKSTRA LOOP
        // -----------------------------------------
        while (!pq.isEmpty()) {
            // Extract minimum distance node
            MinHeapNode current = pq.extractMin();
            int currentDist = current.key;     // distance
            int u = current.value;             // stop ID

            // Skip if already visited
            if (visited[u]) continue;
            visited[u] = true;

            // Explore all roads from current stop u
            Edge* temp = g.getAdjList(u);

            while (temp != nullptr) {
                int v = temp->to;      // destination stop
                int weight = temp->weight;    // road distance

                // Relaxation step: if we found a shorter path to v
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.insertKey(dist[v], v);  // key=distance, value=stopID
                }

                temp = temp->next;  // Check next road
            }
        }

        delete[] visited;  // Free memory
    }

    // Reconstructs and prints shortest path using parent[]
    void printPath(int dest, int* parent, Graph& g) {
        if (dest == -1) {
            cout << "Invalid destination!" << endl;
            return;
        }

        int n = g.getStopsCount();

        // Dynamic allocation based on actual graph size
        int* path = new int[n];
        int index = 0;
        int current = dest;

        // Build path from destination to source
        while (current != -1) {
            path[index] = current;
            index++;
            current = parent[current];
        }

        // Check if source was reached
        if (index == 0) {
            cout << "No path exists!" << endl;
            delete[] path;
            return;
        }

        // Print path from source to destination
        cout << "Path: ";
        for (int i = index - 1; i >= 0; i--) {
            cout << g.getName(path[i]);  // Print stop name
            if (i != 0) cout << " -> ";
        }
        cout << endl;

        delete[] path;  // Free memory
    }

    // -----------------------------------------------------
    // Print shortest distance to a destination
    // -----------------------------------------------------
    void printDistance(int dest, int* dist, Graph& g) {
        if (dist[dest] == 999999999) {
            cout << "No path to " << g.getName(dest) << endl;
        }
        else {
            cout << "Shortest distance to " << g.getName(dest)
                << " is: " << dist[dest] << " meters" << endl;
        }
    }

    // -----------------------------------------------------
    // Finds and displays shortest path with distance
    // -----------------------------------------------------
    void findShortestPath(Graph& g, int source, int destination) {
        int n = g.getStopsCount();

        // Dynamically allocate arrays
        int* dist = new int[n];
        int* parent = new int[n];

        // Run Dijkstra
        runDijkstra(g, source, dist, parent);

        // Display results
        cout << "\n========================================" << endl;
        cout << "From: " << g.getName(source) << endl;
        cout << "To: " << g.getName(destination) << endl;
        cout << "========================================" << endl;

        printDistance(destination, dist, g);
        printPath(destination, parent, g);

        cout << "========================================\n" << endl;

        // Free memory
        delete[] dist;
        delete[] parent;
    }

    // -----------------------------------------------------
    // Find shortest paths to ALL stops from source
    // -----------------------------------------------------
    void findAllPaths(Graph& g, int source) {
        int n = g.getStopsCount();

        int* dist = new int[n];
        int* parent = new int[n];

        runDijkstra(g, source, dist, parent);

        cout << "\n=======================================" << endl;
        cout << "Shortest paths from: " << g.getName(source) << endl;
        cout << "========================================" << endl;

        for (int i = 0; i < n; i++) {
            if (i == source) continue;  // Skip source itself

            cout << "\nTo " << g.getName(i) << ":" << endl;
            printDistance(i, dist, g);
            printPath(i, parent, g);
        }

        cout << "========================================\n" << endl;

        delete[] dist;
        delete[] parent;
    }
};

