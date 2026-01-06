#pragma once
#include <iostream>
#include <string>
using namespace std;

// Hospital node for the Max Heap
struct HospitalHeapNode {
    string hospitalID;
    string name;
    int availableBeds;
    int nodeIndex;

    HospitalHeapNode();
    HospitalHeapNode(string id, string n, int beds, int idx);
};

// Hospital class with complete information
class Hospital {
private:
    string hospitalID;
    string name;
    string sector;
    int totalBeds;
    int availableBeds;
    string specialization;
    float latitude;
    float longitude;
    int graphNodeIndex;

public:
    Hospital();
    Hospital(string id, string n, string sec, int total, string spec, float lat, float lon);

    // Getter functions 
    string getHospitalID() const;
    string getName() const;
    string getSector() const;
    int getTotalBeds() const;
    int getAvailableBeds() const;
    string getSpecialization() const;
    float getLatitude() const;
    float getLongitude() const;
    int getGraphNodeIndex() const;

    // Setter functions 
    void setHospitalID(string id);
    void setName(string n);
    void setSector(string s);
    void setTotalBeds(int t);
    void setAvailableBeds(int a);
    void setSpecialization(string s);
    void setLatitude(float l);
    void setLongitude(float l);
    void setGraphNodeIndex(int idx);

    // Bed management
    bool allocateBed();
    void releaseBed();

    void display() const;
};

// Max Heap for emergency bed availability
class HospitalMaxHeap {
private:
    HospitalHeapNode* heap;
    int capacity;
    int size;

    int parent(int i);
    int leftChild(int i);
    int rightChild(int i);
    void swap(int i, int j);
    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    HospitalMaxHeap(int cap);
    ~HospitalMaxHeap();

    void insert(string hospitalID, string name, int beds, int nodeIdx);
    HospitalHeapNode getMax();
    HospitalHeapNode extractMax();
    void updateBeds(string hospitalID, int newBedCount);
    void displayHeap();
    bool isEmpty();
    int getSize();
};