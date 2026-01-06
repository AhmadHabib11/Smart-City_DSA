#pragma once
#include <iostream>
#include <string>
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\ChainingHashTable.h"
#include "Citizen.h"
using namespace std;

// Data structures used in this module:
// - Singly linked lists for: people in a family, families in a house,
//   houses in a street, streets in a sector, sectors in the tree.
// - External hash table (ChainingHashTable) points to Citizen by CNIC.

// Person node stored inside a family (singly linked list)
struct PersonNode {
    Citizen* person;   // points to a Citizen; tree does not own it
    PersonNode* next;  // next person in the family
    PersonNode(Citizen* p = nullptr) : person(p), next(nullptr) {}
};

// Family node stored inside a house (singly linked list)
struct FamilyNode {
    string id;         // family identifier
    PersonNode* people;// head of people list
    FamilyNode* next;  // next family in the house
    FamilyNode(const string& i = "") : id(i), people(nullptr), next(nullptr) {}
    ~FamilyNode() {
        // free people list
        PersonNode* it = people;
        while (it) { PersonNode* d = it; it = it->next; delete d; }
    }
};

// House node stored inside a street (singly linked list)
struct HouseNode {
    string id;         // house number or code
    FamilyNode* families; // head of families list
    HouseNode* next;   // next house in the street
    HouseNode(const string& i = "") : id(i), families(nullptr), next(nullptr) {}
    ~HouseNode() {
        // free families list
        FamilyNode* it = families;
        while (it) { FamilyNode* d = it; it = it->next; delete d; }
    }
};

// Street node stored inside a sector (singly linked list)
struct StreetNode {
    string name;       // street name
    HouseNode* houses; // head of houses list
    StreetNode* next;  // next street in the sector
    StreetNode(const string& n = "") : name(n), houses(nullptr), next(nullptr) {}
    ~StreetNode() {
        // free houses list
        HouseNode* it = houses;
        while (it) { HouseNode* d = it; it = it->next; delete d; }
    }
};

// Sector node stored at top level (singly linked list)
struct SectorNode {
    string name;       // sector name
    StreetNode* streets; // head of streets list
    SectorNode* next;  // next sector in the tree
    SectorNode(const string& n = "") : name(n), streets(nullptr), next(nullptr) {}
    ~SectorNode() {
        // free streets list
        StreetNode* it = streets;
        while (it) { StreetNode* d = it; it = it->next; delete d; }
    }
};

// Population tree: Sector -> Street -> House -> Family -> Person
class PopulationTree {
private:
    SectorNode* sectors;            // head of sectors list
    ChainingHashTable* citizenIndex;// external hash table (not owned)

    // Find helpers (linear scans on singly linked lists)
    SectorNode* findSector(const string& sectorName) const;
    StreetNode* findStreet(SectorNode* sector, const string& streetName) const;
    HouseNode* findHouse(StreetNode* street, const string& houseId) const;
    FamilyNode* findFamily(HouseNode* house, const string& familyId) const;

public:
    PopulationTree(ChainingHashTable* index = nullptr);
    ~PopulationTree();

    // Add nodes or do nothing if they already exist
    bool addSector(const string& sectorName);
    bool addStreet(const string& sectorName, const string& streetName);
    bool addHouse(const string& sectorName, const string& streetName, const string& houseId);
    bool addFamily(const string& sectorName, const string& streetName, const string& houseId, const string& familyId);
    bool addIndividual(const string& sectorName, const string& streetName, const string& houseId, const string& familyId, Citizen* person);

    // Reports (simple counts and prints)
    void reportAgeDistribution() const;
    void reportOccupationSummary() const;
    void reportGenderRatio() const;
    void reportPopulationDensity() const;

    // Print full tree structure
    void printAll() const;
};

