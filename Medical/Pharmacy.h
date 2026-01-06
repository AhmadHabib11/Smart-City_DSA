#pragma once
#include <iostream>
#include <string>
using namespace std;

class Pharmacy {
private:
    string pharmacyID;
    string name;
    string sector;
    float latitude;
    float longitude;

public:
    Pharmacy();
    Pharmacy(string id, string n, string sec, float lat, float lon);

    // Getter functions
    string getPharmacyID() const;
    string getName() const;
    string getSector() const;
    float getLatitude() const;
    float getLongitude() const;

    // Setter functions
    void setPharmacyID(string id);
    void setName(string n);
    void setSector(string s);
    void setLatitude(float l);
    void setLongitude(float l);

    void display() const;
};