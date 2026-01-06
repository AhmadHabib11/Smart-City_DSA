#pragma once
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

#include "Hospital.h"
#include "Doctor.h"
#include "Patient.h"
#include "Pharmacy.h"
#include "Medicine.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\ChainingHashTable.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\Graph.h"

class MedicalSector {
private:
    // Hash tables for fast lookup
    ChainingHashTable* medicineHashByName;
    ChainingHashTable* medicineHashByFormula;
    ChainingHashTable* doctorHash;
    ChainingHashTable* hospitalHash;
    ChainingHashTable* patientHash;
    ChainingHashTable* pharmacyHash;

    // Max heap for emergency bed availability
    HospitalMaxHeap* emergencyHeap;

    // Graph for location based queries
    Graph* cityGraph;

    // Array to store all hospitals for iteration
    Hospital** hospitalArray;
    int hospitalArrayCapacity;
    int hospitalCount;

    int doctorCount;
    int patientCount;
    int pharmacyCount;
    int medicineCount;

public:
    MedicalSector(int hashCapacity, int heapCapacity, Graph* graph, int maxHospitals = 50);
    ~MedicalSector();

    // Hospital Management
    void registerHospital(string id, string name, string sector, int totalBeds, string specialization, float lat, float lon);
    void displayAllHospitals();
    Hospital* getHospital(string hospitalID);

    // Doctor Management
    void registerDoctor(string id, string name, string specialization, string hospitalID, string phone);
    void searchDoctorsBySpecialization(string specialization);

    // Patient Management
    void registerPatient(string id, string name, int age, string disease, string hospitalID, bool emergency = false);
    void dischargePatient(string patientID);

    // Pharmacy and Medicine Management
    void registerPharmacy(string id, string name, string sector, float lat, float lon);
    void addMedicine(string name, string formula, int price, string pharmacyID, int stock = 100);
    void searchMedicineByName(string name);
    void searchMedicineByFormula(string formula);

    // Emergency and Location Based Services
    void displayEmergencyBedStatus();
    void findNearestHospital(float userLat, float userLon);
    double calculateDistance(float lat1, float lon1, float lat2, float lon2);

    // Statistics
    void displayStatistics();
};