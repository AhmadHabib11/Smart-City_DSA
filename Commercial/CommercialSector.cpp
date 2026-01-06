#include "CommercialSector.h"

CommercialSector::CommercialSector(int hashCapacity, Graph* graph, int maxMalls, int maxProducts) {
    productHashByName = new ChainingHashTable(hashCapacity);
    productHashByCategory = new ChainingHashTable(hashCapacity);
    mallHash = new ChainingHashTable(hashCapacity);

    cityGraph = graph;

    mallArrayCapacity = maxMalls;
    mallArray = new Mall*[mallArrayCapacity];
    mallCount = 0;

    productArrayCapacity = maxProducts;
    productArray = new Product*[productArrayCapacity];
    productCount = 0;
}

CommercialSector::~CommercialSector() {
    delete productHashByName;
    delete productHashByCategory;
    delete mallHash;

    for (int i = 0; i < mallCount; i++) {
        delete mallArray[i];
    }
    delete[] mallArray;

    for (int i = 0; i < productCount; i++) {
        delete productArray[i];
    }
    delete[] productArray;
}

void CommercialSector::registerMall(string id, string name, string sector, int shops,
    double lat, double lon, bool parking, bool foodCourt) {
    if (mallHash->search(id) != nullptr) {
        cout << "Mall with ID " << id << " already exists!" << endl;
        return;
    }

    if (mallCount >= mallArrayCapacity) {
        cout << "Mall array is full! Cannot add more malls." << endl;
        return;
    }

    Mall* m = new Mall(id, name, sector, shops, lat, lon, parking, foodCourt);

    int nodeIndex = cityGraph->addNode(name, lat, lon);
    m->setGraphNodeIndex(nodeIndex);

    mallHash->insert(id, (void*)m);

    mallArray[mallCount] = m;
    mallCount++;

    cout << "Mall registered successfully!" << endl;
    m->display();
}

void CommercialSector::displayAllMalls() {
    cout << "\n========== ALL SHOPPING MALLS ==========" << endl;
    cout << "Total Malls: " << mallCount << endl;
    cout << "========================================\n" << endl;

    for (int i = 0; i < mallCount; i++) {
        cout << (i + 1) << ". ";
        mallArray[i]->display();
    }
    cout << endl;
}

Mall* CommercialSector::getMall(string mallID) {
    void* result = mallHash->search(mallID);
    if (result == nullptr) return nullptr;
    return (Mall*)result;
}

void CommercialSector::addProduct(string id, string name, string category, int price,
    string mallID, int stock, string brand) {
    if (productHashByName->search(id) != nullptr) {
        cout << "Product with ID " << id << " already exists!" << endl;
        return;
    }

    if (mallHash->search(mallID) == nullptr) {
        cout << "Mall ID " << mallID << " not found!" << endl;
        return;
    }

    if (productCount >= productArrayCapacity) {
        cout << "Product array is full! Cannot add more products." << endl;
        return;
    }

    Product* p = new Product(id, name, category, price, mallID, stock, brand);

    productHashByName->insert(id, (void*)p);
    productHashByCategory->insert(category + "_" + id, (void*)p);

    productArray[productCount] = p;
    productCount++;

    cout << "Product added successfully!" << endl;
    p->display();
}

void CommercialSector::searchProductByName(string productID) {
    Product* p = (Product*)productHashByName->search(productID);

    if (p == nullptr) {
        cout << "Product with ID '" << productID << "' not found!" << endl;
        return;
    }

    cout << "\n=== Product Found ===" << endl;
    p->display();

    Mall* m = (Mall*)mallHash->search(p->getMallID());
    if (m != nullptr) {
        cout << "Available at: ";
        m->display();
    }
}

void CommercialSector::searchProductsByCategory(string category) {
    cout << "\n=== Products in Category: " << category << " ===" << endl;

    bool found = false;
    int count = 0;

    for (int i = 0; i < productCount; i++) {
        if (productArray[i]->getCategory() == category) {
            count++;
            cout << count << ". ";
            productArray[i]->display();
            found = true;
        }
    }

    if (!found) {
        cout << "No products found in category '" << category << "'" << endl;
    }
    else {
        cout << "\nTotal products found: " << count << endl;
    }
    cout << endl;
}

void CommercialSector::displayAllProducts() {
    cout << "\n========== ALL PRODUCTS ==========" << endl;
    cout << "Total Products: " << productCount << endl;
    cout << "==================================\n" << endl;

    for (int i = 0; i < productCount; i++) {
        cout << (i + 1) << ". ";
        productArray[i]->display();
    }
    cout << endl;
}

void CommercialSector::buyProduct(string productID, int quantity) {
    Product* p = (Product*)productHashByName->search(productID);

    if (p == nullptr) {
        cout << "Product not found!" << endl;
        return;
    }

    if (p->getStock() < quantity) {
        cout << "Insufficient stock! Available: " << p->getStock()
            << " | Requested: " << quantity << endl;
        return;
    }

    p->reduceStock(quantity);
    int totalCost = p->getPrice() * quantity;

    cout << "\n=== PURCHASE SUCCESSFUL ===" << endl;
    cout << "Product: " << p->getName() << endl;
    cout << "Quantity: " << quantity << endl;
    cout << "Unit Price: Rs." << p->getPrice() << endl;
    cout << "Total Cost: Rs." << totalCost << endl;
    cout << "Remaining Stock: " << p->getStock() << endl;

    Mall* m = (Mall*)mallHash->search(p->getMallID());
    if (m != nullptr) {
        cout << "Mall: " << m->getName() << " (" << m->getSector() << ")" << endl;
    }
    cout << "===========================\n" << endl;
}

void CommercialSector::restockProduct(string productID, int quantity) {
    Product* p = (Product*)productHashByName->search(productID);

    if (p == nullptr) {
        cout << "Product not found!" << endl;
        return;
    }

    p->addStock(quantity);
    cout << "Product restocked! New stock: " << p->getStock() << endl;
}

void CommercialSector::findNearestMall(double userLat, double userLon) {
    if (mallCount == 0) {
        cout << "No malls registered!" << endl;
        return;
    }

    cout << "\n=== Finding Nearest Mall ===" << endl;
    cout << "User Location: (" << userLat << ", " << userLon << ")" << endl;

    double minDistance = 999999999.0;
    Mall* nearestMall = nullptr;

    for (int i = 0; i < mallCount; i++) {
        double dist = calculateDistance(userLat, userLon,
            mallArray[i]->getLatitude(),
            mallArray[i]->getLongitude());

        if (dist < minDistance) {
            minDistance = dist;
            nearestMall = mallArray[i];
        }
    }

    if (nearestMall != nullptr) {
        cout << "\nNearest Mall Found!" << endl;
        cout << "Distance: " << (int)minDistance << " meters" << endl;
        nearestMall->display();
    }
    cout << endl;
}

void CommercialSector::findMallsInSector(string sector) {
    cout << "\n=== Malls in Sector: " << sector << " ===" << endl;

    bool found = false;
    int count = 0;

    for (int i = 0; i < mallCount; i++) {
        if (mallArray[i]->getSector() == sector) {
            count++;
            cout << count << ". ";
            mallArray[i]->display();
            found = true;
        }
    }

    if (!found) {
        cout << "No malls found in sector " << sector << endl;
    }
    else {
        cout << "\nTotal malls found: " << count << endl;
    }
    cout << endl;
}

void CommercialSector::findMallsWithParking() {
    cout << "\n=== Malls with Parking Facility ===" << endl;

    int count = 0;
    for (int i = 0; i < mallCount; i++) {
        if (mallArray[i]->getHasParking()) {
            count++;
            cout << count << ". ";
            mallArray[i]->display();
        }
    }

    if (count == 0) {
        cout << "No malls with parking found!" << endl;
    }
    cout << endl;
}

void CommercialSector::findMallsWithFoodCourt() {
    cout << "\n=== Malls with Food Court ===" << endl;

    int count = 0;
    for (int i = 0; i < mallCount; i++) {
        if (mallArray[i]->getHasFoodCourt()) {
            count++;
            cout << count << ". ";
            mallArray[i]->display();
        }
    }

    if (count == 0) {
        cout << "No malls with food court found!" << endl;
    }
    cout << endl;
}

double CommercialSector::calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dx = lat2 - lat1;
    double dy = lon2 - lon1;
    return sqrt(dx * dx + dy * dy) * 111000;
}

void CommercialSector::displayStatistics() {
    cout << "\n========== COMMERCIAL SECTOR STATISTICS ==========" << endl;
    cout << "Total Malls: " << mallCount << endl;
    cout << "Total Products: " << productCount << endl;
    cout << "Hash Table Collisions (Product-Name): "
        << productHashByName->getCollisionCount() << endl;
    cout << "Hash Table Collisions (Product-Category): "
        << productHashByCategory->getCollisionCount() << endl;
    cout << "==================================================\n" << endl;
}

void CommercialSector::displayCategorySummary() {
    cout << "\n=== Product Categories ===" << endl;

    string categories[100];
    int categoryCount[100];
    int uniqueCategories = 0;

    for (int i = 0; i < productCount; i++) {
        string cat = productArray[i]->getCategory();

        bool found = false;
        for (int j = 0; j < uniqueCategories; j++) {
            if (categories[j] == cat) {
                categoryCount[j]++;
                found = true;
                break;
            }
        }

        if (!found && uniqueCategories < 100) {
            categories[uniqueCategories] = cat;
            categoryCount[uniqueCategories] = 1;
            uniqueCategories++;
        }
    }

    for (int i = 0; i < uniqueCategories; i++) {
        cout << (i + 1) << ". " << categories[i]
            << " (" << categoryCount[i] << " products)" << endl;
    }
    cout << endl;
}