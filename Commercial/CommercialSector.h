#pragma once
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

#include "Mall.h"
#include "Product.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\ChainingHashTable.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Graph.h"

class CommercialSector {
private:
    ChainingHashTable* productHashByName;
    ChainingHashTable* productHashByCategory;
    ChainingHashTable* mallHash;

    Graph* cityGraph;

    Mall** mallArray;
    int mallArrayCapacity;
    int mallCount;

    Product** productArray;
    int productArrayCapacity;
    int productCount;

public:
    CommercialSector(int hashCapacity, Graph* graph, int maxMalls = 50, int maxProducts = 1000);
    ~CommercialSector();

    // Mall Management
    void registerMall(string id, string name, string sector, int shops,
        double lat, double lon, bool parking = true, bool foodCourt = true);
    void displayAllMalls();
    Mall* getMall(string mallID);

    // Product Management
    void addProduct(string id, string name, string category, int price,
        string mallID, int stock, string brand = "");
    void searchProductByName(string productID);
    void searchProductsByCategory(string category);
    void displayAllProducts();

    // Shopping Features
    void buyProduct(string productID, int quantity);
    void restockProduct(string productID, int quantity);

    // Location Based Services
    void findNearestMall(double userLat, double userLon);
    void findMallsInSector(string sector);

    // Search by Facilities
    void findMallsWithParking();
    void findMallsWithFoodCourt();

    // Helper Functions
    double calculateDistance(double lat1, double lon1, double lat2, double lon2);

    // Statistics
    void displayStatistics();
    void displayCategorySummary();
};