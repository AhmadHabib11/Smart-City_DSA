#pragma once
#include <iostream>
#include <string>
using namespace std;

class Product {
private:
    string productID;
    string name;
    string category;
    int price;
    string mallID;
    int stockQuantity;
    string brand;

public:
    Product();
    Product(string id, string n, string cat, int p, string mID, int stock, string b = "");

    // Getter functions
    string getProductID() const;
    string getName() const;
    string getCategory() const;
    int getPrice() const;
    string getMallID() const;
    int getStock() const;
    string getBrand() const;

    // Setter functions
    void setProductID(string id);
    void setName(string n);
    void setCategory(string c);
    void setPrice(int p);
    void setMallID(string m);
    void setStock(int s);
    void setBrand(string b);

    // Stock management
    bool reduceStock(int quantity);
    void addStock(int quantity);

    void display() const;
};