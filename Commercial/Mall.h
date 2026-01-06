#pragma once
#include <iostream>
#include <string>
using namespace std;

class Mall {
private:
    string mallID;
    string name;
    string sector;
    int numberOfShops;
    string facilities;
    double latitude;   
    double longitude;
    int graphNodeIndex;
    bool hasParking;
    bool hasFoodCourt;

public:
    Mall();
    Mall(string id, string n, string sec, int shops, double lat, double lon, bool parking = true, bool foodCourt = true);

    // Getter functions 
    string getMallID() const;
    string getName() const;
    string getSector() const;
    int getNumberOfShops() const;
    string getFacilities() const;
    double getLatitude() const;
    double getLongitude() const;
    int getGraphNodeIndex() const;
    bool getHasParking() const;
    bool getHasFoodCourt() const;

    // Setter functions
    void setMallID(string id);
    void setName(string n);
    void setSector(string s);
    void setNumberOfShops(int n);
    void setFacilities(string f);
    void setLatitude(double l);
    void setLongitude(double l);
    void setGraphNodeIndex(int idx);
    void setHasParking(bool p);
    void setHasFoodCourt(bool f);

    void display() const;
};