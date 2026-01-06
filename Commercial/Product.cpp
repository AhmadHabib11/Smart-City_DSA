#include "Product.h"

Product::Product() {
    productID = "";
    name = "";
    category = "";
    price = 0;
    mallID = "";
    stockQuantity = 0;
    brand = "";
}

Product::Product(string id, string n, string cat, int p, string mID, int stock, string b) {
    productID = id;
    name = n;
    category = cat;
    price = p;
    mallID = mID;
    stockQuantity = stock;
    brand = b;
}

string Product::getProductID() const {
    return productID;
}

string Product::getName() const {
    return name;
}

string Product::getCategory() const {
    return category;
}

int Product::getPrice() const {
    return price;
}

string Product::getMallID() const {
    return mallID;
}

int Product::getStock() const {
    return stockQuantity;
}

string Product::getBrand() const {
    return brand;
}

void Product::setProductID(string id) {
    productID = id;
}

void Product::setName(string n) {
    name = n;
}

void Product::setCategory(string c) {
    category = c;
}

void Product::setPrice(int p) {
    price = p;
}

void Product::setMallID(string m) {
    mallID = m;
}

void Product::setStock(int s) {
    stockQuantity = s;
}

void Product::setBrand(string b) {
    brand = b;
}

bool Product::reduceStock(int quantity) {
    if (stockQuantity >= quantity) {
        stockQuantity -= quantity;
        return true;
    }
    return false;
}

void Product::addStock(int quantity) {
    stockQuantity += quantity;
}

void Product::display() const {
    cout << "Product: " << name << " (ID: " << productID << ")" << " | Category: " << category << " | Price: Rs." << price  << " | Stock: " << stockQuantity << " | Mall: " << mallID;

    if (brand != "") {
        cout << " | Brand: " << brand;
    }
    cout << endl;
}