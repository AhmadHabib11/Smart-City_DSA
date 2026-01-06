#include "Medicine.h"

Medicine::Medicine() {
    name = "";
    formula = "";
    price = 0;
    pharmacyID = "";
    stockQuantity = 0;
}

Medicine::Medicine(string n, string f, int p, string phID, int stock) {
    name = n;
    formula = f;
    price = p;
    pharmacyID = phID;
    stockQuantity = stock;
}

string Medicine::getName() const {
    return name;
}

string Medicine::getFormula() const {
    return formula;
}

int Medicine::getPrice() const {
    return price;
}

string Medicine::getPharmacyID() const {
    return pharmacyID;
}

int Medicine::getStock() const {
    return stockQuantity;
}

void Medicine::setName(string n) {
    name = n;
}

void Medicine::setFormula(string f) {
    formula = f;
}

void Medicine::setPrice(int p) {
    price = p;
}

void Medicine::setPharmacyID(string id) {
    pharmacyID = id;
}

void Medicine::setStock(int s) {
    stockQuantity = s;
}

void Medicine::display() const {
    cout << "Medicine: " << name  << " | Formula: " << formula   << " | Price: Rs." << price  << " | Pharmacy: " << pharmacyID  << " | Stock: " << stockQuantity << endl;
}