#include "Mall.h"

Mall::Mall() {
    mallID = "";
    name = "";
    sector = "";
    numberOfShops = 0;
    facilities = "";
    latitude = 0.0;
    longitude = 0.0;
    graphNodeIndex = -1;
    hasParking = false;
    hasFoodCourt = false;
}

Mall::Mall(string id, string n, string sec, int shops, double lat, double lon, bool parking, bool foodCourt) {
    mallID = id;
    name = n;
    sector = sec;
    numberOfShops = shops;
    latitude = lat;
    longitude = lon;
    graphNodeIndex = -1;
    hasParking = parking;
    hasFoodCourt = foodCourt;

    facilities = "";
    if (parking) {
        facilities += "Parking, ";
    }
    if (foodCourt) {
        facilities += "Food Court, ";
    }
    if (facilities.length() > 0) {
        facilities = facilities.substr(0, facilities.length() - 2);
    }
}

string Mall::getMallID() const {
    return mallID;
}

string Mall::getName() const {
    return name;
}

string Mall::getSector() const {
    return sector;
}

int Mall::getNumberOfShops() const {
    return numberOfShops;
}

string Mall::getFacilities() const {
    return facilities;
}

double Mall::getLatitude() const {
    return latitude;
}

double Mall::getLongitude() const {
    return longitude;
}

int Mall::getGraphNodeIndex() const {
    return graphNodeIndex;
}

bool Mall::getHasParking() const {
    return hasParking;
}

bool Mall::getHasFoodCourt() const {
    return hasFoodCourt;
}

void Mall::setMallID(string id) {
    mallID = id;
}

void Mall::setName(string n) {
    name = n;
}

void Mall::setSector(string s) {
    sector = s;
}

void Mall::setNumberOfShops(int n) {
    numberOfShops = n;
}

void Mall::setFacilities(string f) {
    facilities = f;
}

void Mall::setLatitude(double l) {
    latitude = l;
}

void Mall::setLongitude(double l) {
    longitude = l;
}

void Mall::setGraphNodeIndex(int idx) {
    graphNodeIndex = idx;
}

void Mall::setHasParking(bool p) {
    hasParking = p;
}

void Mall::setHasFoodCourt(bool f) {
    hasFoodCourt = f;
}

void Mall::display() const {
    cout << "Mall: " << name << " (ID: " << mallID << ")" << " | Sector: " << sector  << " | Shops: " << numberOfShops << " | Facilities: " << facilities << " | Location: (" << latitude << ", " << longitude << ")" << " | Graph Node: " << graphNodeIndex << endl;
}