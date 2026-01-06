#include "Hospital.h"

// Hospital Heap Node Implementation
HospitalHeapNode::HospitalHeapNode() {
    hospitalID = "";
    name = "";
    availableBeds = 0;
    nodeIndex = -1;
}

HospitalHeapNode::HospitalHeapNode(string id, string n, int beds, int idx) {
    hospitalID = id;
    name = n;
    availableBeds = beds;
    nodeIndex = idx;
}

// Hospital Implementation
Hospital::Hospital() {
    hospitalID = "";
    name = "";
    sector = "";
    totalBeds = 0;
    availableBeds = 0;
    specialization = "";
    latitude = 0.0;
    longitude = 0.0;
    graphNodeIndex = -1;
}

Hospital::Hospital(string id, string n, string sec, int total, string spec, float lat, float lon) {
    hospitalID = id;
    name = n;
    sector = sec;
    totalBeds = total;
    availableBeds = total;
    specialization = spec;
    latitude = lat;
    longitude = lon;
    graphNodeIndex = -1;
}

string Hospital::getHospitalID() const {
    return hospitalID;
}

string Hospital::getName() const {
    return name;
}

string Hospital::getSector() const {
    return sector;
}

int Hospital::getTotalBeds() const {
    return totalBeds;
}

int Hospital::getAvailableBeds() const {
    return availableBeds;
}

string Hospital::getSpecialization() const {
    return specialization;
}

float Hospital::getLatitude() const {
    return latitude;
}

float Hospital::getLongitude() const {
    return longitude;
}

int Hospital::getGraphNodeIndex() const {
    return graphNodeIndex;
}

void Hospital::setHospitalID(string id) {
    hospitalID = id;
}

void Hospital::setName(string n) {
    name = n;
}

void Hospital::setSector(string s) {
    sector = s;
}

void Hospital::setTotalBeds(int t) {
    totalBeds = t;
}

void Hospital::setAvailableBeds(int a) {
    availableBeds = a;
}

void Hospital::setSpecialization(string s) {
    specialization = s;
}

void Hospital::setLatitude(float l) {
    latitude = l;
}

void Hospital::setLongitude(float l) {
    longitude = l;
}

void Hospital::setGraphNodeIndex(int idx) {
    graphNodeIndex = idx;
}

bool Hospital::allocateBed() {
    if (availableBeds > 0) {
        availableBeds--;
        return true;
    }
    return false;
}

void Hospital::releaseBed() {
    if (availableBeds < totalBeds) {
        availableBeds++;
    }
}

void Hospital::display() const {
    cout << "Hospital: " << name << " (ID: " << hospitalID << ")" << " | Sector: " << sector << " | Beds: " << availableBeds << "/" << totalBeds << " | Specialization: " << specialization << " | Location: (" << latitude << ", " << longitude << ")" << endl;
}

// Hospital Max Heap Implementation
HospitalMaxHeap::HospitalMaxHeap(int cap) {
    capacity = cap;
    size = 0;
    heap = new HospitalHeapNode[capacity];
}

HospitalMaxHeap::~HospitalMaxHeap() {
    delete[] heap;
}

int HospitalMaxHeap::parent(int i) {
    return (i - 1) / 2;
}

int HospitalMaxHeap::leftChild(int i) {
    return 2 * i + 1;
}

int HospitalMaxHeap::rightChild(int i) {
    return 2 * i + 2;
}

void HospitalMaxHeap::swap(int i, int j) {
    HospitalHeapNode temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}

void HospitalMaxHeap::heapifyUp(int index) {
while (true) {
    if (index > 0) {
        if (heap[parent(index)].availableBeds < heap[index].availableBeds) {
            swap(index, parent(index));
            index = parent(index);
        } else {
            break;
        }
    } else {
        break;
    }
}

}

void HospitalMaxHeap::heapifyDown(int index) {
    int largest = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < size) {
        if (heap[left].availableBeds > heap[largest].availableBeds) {
            largest = left;
        }
    }

    if (right < size) {
        if (heap[right].availableBeds > heap[largest].availableBeds) {
            largest = right;
        }
    }

    if (largest != index) {
        swap(index, largest);
        heapifyDown(largest);
    }
}

void HospitalMaxHeap::insert(string hospitalID, string name, int beds, int nodeIdx) {
    if (size >= capacity) {
        cout << "Heap is full!" << endl;
        return;
    }

    heap[size] = HospitalHeapNode(hospitalID, name, beds, nodeIdx);
    heapifyUp(size);
    size++;
}

HospitalHeapNode HospitalMaxHeap::getMax() {
    if (size == 0) {
        return HospitalHeapNode();
    }
    return heap[0];
}

HospitalHeapNode HospitalMaxHeap::extractMax() {
    if (size == 0) {
        cout << "Heap is empty!" << endl;
        return HospitalHeapNode();
    }

    HospitalHeapNode root = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapifyDown(0);

    return root;
}

void HospitalMaxHeap::updateBeds(string hospitalID, int newBedCount) {
    int index = -1;
    for (int i = 0; i < size; i++) {
        if (heap[i].hospitalID == hospitalID) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Hospital not found in heap!" << endl;
        return;
    }

    int oldBeds = heap[index].availableBeds;
    heap[index].availableBeds = newBedCount;

    if (newBedCount > oldBeds) {
        heapifyUp(index);
    }
    else {
        heapifyDown(index);
    }
}

void HospitalMaxHeap::displayHeap() {
    cout << "\n=== Emergency Bed Availability (Max-Heap) ===" << endl;
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << heap[i].name
             << " (" << heap[i].hospitalID << ")" 
             << " - Available Beds: " << heap[i].availableBeds << endl;
    }
    cout << "============================================\n" << endl;
}

bool HospitalMaxHeap::isEmpty() {
    return size == 0;
}

int HospitalMaxHeap::getSize() {
    return size;
}