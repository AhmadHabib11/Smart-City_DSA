#pragma once
#include <iostream>
#include <string>
using namespace std;

class Medicine {
private:
    string name;
    string formula;
    int price;
    string pharmacyID;
    int stockQuantity;

public:
    Medicine();
    Medicine(string n, string f, int p, string phID, int stock = 100);

    // Getter functions
    string getName() const;
    string getFormula() const;
    int getPrice() const;
    string getPharmacyID() const;
    int getStock() const;

    // Setter functions
    void setName(string n);
    void setFormula(string f);
    void setPrice(int p);
    void setPharmacyID(string id);
    void setStock(int s);

    void display() const;
};