#include "Pharmacy.h"

Pharmacy::Pharmacy() {
    pharmacyID = "";
    name = "";
    sector = "";
    latitude = 0.0;
    longitude = 0.0;
}

Pharmacy::Pharmacy(string id, string n, string sec, float lat, float lon) {
    pharmacyID = id;
    name = n;
    sector = sec;
    latitude = lat;
    longitude = lon;
}

string Pharmacy::getPharmacyID() const {
    return pharmacyID;
}

string Pharmacy::getName() const {
    return name;
}

string Pharmacy::getSector() const {
    return sector;
}

float Pharmacy::getLatitude() const {
    return latitude;
}

float Pharmacy::getLongitude() const {
    return longitude;
}

void Pharmacy::setPharmacyID(string id) {
    pharmacyID = id;
}

void Pharmacy::setName(string n) {
    name = n;
}

void Pharmacy::setSector(string s) {
    sector = s;
}

void Pharmacy::setLatitude(float l) {
    latitude = l;
}

void Pharmacy::setLongitude(float l) {
    longitude = l;
}

void Pharmacy::display() const {
    cout << "Pharmacy: " << name << " (ID: " << pharmacyID << ")" << " | Sector: " << sector << " | Location: (" << latitude << ", " << longitude << ")" << endl;
}