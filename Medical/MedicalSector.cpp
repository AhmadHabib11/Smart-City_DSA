#include "MedicalSector.h"

MedicalSector::MedicalSector(int hashCapacity, int heapCapacity, Graph* graph, int maxHospitals) {
    medicineHashByName = new ChainingHashTable(hashCapacity);
    medicineHashByFormula = new ChainingHashTable(hashCapacity);
    doctorHash = new ChainingHashTable(hashCapacity);
    hospitalHash = new ChainingHashTable(hashCapacity);
    patientHash = new ChainingHashTable(hashCapacity);
    pharmacyHash = new ChainingHashTable(hashCapacity);

    emergencyHeap = new HospitalMaxHeap(heapCapacity);
    cityGraph = graph;

    hospitalArrayCapacity = maxHospitals;
    hospitalArray = new Hospital*[hospitalArrayCapacity];
    hospitalCount = 0;

    doctorCount = 0;
    patientCount = 0;
    pharmacyCount = 0;
    medicineCount = 0;
}

MedicalSector::~MedicalSector() {
    delete medicineHashByName;
    delete medicineHashByFormula;
    delete doctorHash;
    delete hospitalHash;
    delete patientHash;
    delete pharmacyHash;
    delete emergencyHeap;

    for (int i = 0; i < hospitalCount; i++) {
        delete hospitalArray[i];
    }
    delete[] hospitalArray;
}

void MedicalSector::registerHospital(string id, string name, string sector, int totalBeds,
    string specialization, float lat, float lon) {
    
    if (hospitalHash->search(id) != nullptr) {
        cout << "Hospital with ID " << id << " already exists!" << endl;
        return;
    }

    if (hospitalCount >= hospitalArrayCapacity) {
        cout << "Hospital array is full! Cannot add more hospitals." << endl;
        return;
    }

    Hospital* h = new Hospital(id, name, sector, totalBeds, specialization, lat, lon);

    int nodeIndex = cityGraph->addNode(name, lat, lon);
    h->setGraphNodeIndex(nodeIndex);

    hospitalHash->insert(id, (void*)h);

    hospitalArray[hospitalCount] = h;
    hospitalCount++;

    emergencyHeap->insert(id, name, totalBeds, nodeIndex);

    cout << "Hospital registered successfully!" << endl;
    cout << "Hospital: " << name << " | ID: " << id << " | Beds: " << totalBeds   << " | Graph Node: " << nodeIndex << endl;
}

void MedicalSector::displayAllHospitals() {
    cout << "\n========== ALL HOSPITALS ==========" << endl;
    cout << "Total Hospitals: " << hospitalCount << endl;
    cout << "===================================\n" << endl;

    for (int i = 0; i < hospitalCount; i++) {
        cout << (i + 1) << ". ";
        hospitalArray[i]->display();
    }
    cout << endl;
}

Hospital* MedicalSector::getHospital(string hospitalID) {
    void* result = hospitalHash->search(hospitalID);
    if (result == nullptr) return nullptr;
    return (Hospital*)result;
}

void MedicalSector::registerDoctor(string id, string name, string specialization,
    string hospitalID, string phone) {
    
    if (doctorHash->search(id) != nullptr) {
        cout << "Doctor with ID " << id << " already exists!" << endl;
        return;
    }

    if (hospitalHash->search(hospitalID) == nullptr) {
        cout << "Hospital ID " << hospitalID << " not found!" << endl;
        return;
    }

    Doctor* d = new Doctor(id, name, specialization, hospitalID, phone);

    doctorHash->insert(specialization + "_" + id, (void*)d);

    doctorCount++;

    cout << "Doctor registered successfully!" << endl;
    d->display();
}

void MedicalSector::searchDoctorsBySpecialization(string specialization) {
    cout << "\n=== Doctors with Specialization: " << specialization << " ===" << endl;
    cout << "Search functionality requires iteration support." << endl;
    cout << "Use individual doctor lookup by ID for now." << endl;
}

void MedicalSector::registerPatient(string id, string name, int age, string disease,
    string hospitalID, bool emergency) {
    
    if (patientHash->search(id) != nullptr) {
        cout << "Patient with ID " << id << " already exists!" << endl;
        return;
    }

    Hospital* h = (Hospital*)hospitalHash->search(hospitalID);
    if (h == nullptr) {
        cout << "Hospital ID " << hospitalID << " not found!" << endl;
        return;
    }

    if (!h->allocateBed()) {
        cout << "No beds available at " << h->getName() << "!" << endl;

        if (emergency) {
            cout << "EMERGENCY! Finding hospital with available beds..." << endl;
            HospitalHeapNode bestHospital = emergencyHeap->getMax();
            if (bestHospital.availableBeds > 0) {
                cout << "Redirecting to: " << bestHospital.name  << " with " << bestHospital.availableBeds << " available beds" << endl;
                hospitalID = bestHospital.hospitalID;
                h = (Hospital*)hospitalHash->search(hospitalID);
                h->allocateBed();
            }
            else {
                cout << "CRITICAL: No beds available in any hospital!" << endl;
                return;
            }
        }
        else {
            return;
        }
    }

    emergencyHeap->updateBeds(hospitalID, h->getAvailableBeds());

    Patient* p = new Patient(id, name, age, disease, hospitalID, emergency);
    patientHash->insert(id, (void*)p);

    patientCount++;

    cout << "Patient registered successfully!" << endl;
    p->display();
}

void MedicalSector::dischargePatient(string patientID) {
    Patient* p = (Patient*)patientHash->search(patientID);
    if (p == nullptr) {
        cout << "Patient not found!" << endl;
        return;
    }

    Hospital* h = (Hospital*)hospitalHash->search(p->getHospitalID());
    if (h != nullptr) {
        h->releaseBed();
        emergencyHeap->updateBeds(h->getHospitalID(), h->getAvailableBeds());
    }

    cout << "Patient " << p->getName() << " discharged from "
         << h->getName() << endl;

    patientHash->remove(patientID);
    delete p;
    patientCount--;
}

void MedicalSector::registerPharmacy(string id, string name, string sector, float lat, float lon) {
    if (pharmacyHash->search(id) != nullptr) {
        cout << "Pharmacy already exists!" << endl;
        return;
    }

    Pharmacy* ph = new Pharmacy(id, name, sector, lat, lon);
    pharmacyHash->insert(id, (void*)ph);

    cityGraph->addNode(name, lat, lon);

    pharmacyCount++;

    cout << "Pharmacy registered successfully!" << endl;
    ph->display();
}

void MedicalSector::addMedicine(string name, string formula, int price, string pharmacyID, int stock) {
    if (pharmacyHash->search(pharmacyID) == nullptr) {
        cout << "Pharmacy ID " << pharmacyID << " not found!" << endl;
        return;
    }

    Medicine* m = new Medicine(name, formula, price, pharmacyID, stock);

    medicineHashByName->insert(name, (void*)m);
    medicineHashByFormula->insert(formula, (void*)m);

    medicineCount++;

    cout << "Medicine added successfully!" << endl;
    m->display();
}

void MedicalSector::searchMedicineByName(string name) {
    Medicine* m = (Medicine*)medicineHashByName->search(name);

    if (m == nullptr) {
        cout << "Medicine '" << name << "' not found!" << endl;
        return;
    }

    cout << "\n=== Medicine Found ===" << endl;
    m->display();

    Pharmacy* ph = (Pharmacy*)pharmacyHash->search(m->getPharmacyID());
    if (ph != nullptr) {
        cout << "Available at: ";
        ph->display();
    }
}

void MedicalSector::searchMedicineByFormula(string formula) {
    Medicine* m = (Medicine*)medicineHashByFormula->search(formula);

    if (m == nullptr) {
        cout << "Medicine with formula '" << formula << "' not found!" << endl;
        return;
    }

    cout << "\n=== Medicine Found ===" << endl;
    m->display();

    Pharmacy* ph = (Pharmacy*)pharmacyHash->search(m->getPharmacyID());
    if (ph != nullptr) {
        cout << "Available at: ";
        ph->display();
    }
}

void MedicalSector::displayEmergencyBedStatus() {
    emergencyHeap->displayHeap();
}

void MedicalSector::findNearestHospital(float userLat, float userLon) {
    if (hospitalCount == 0) {
        cout << "No hospitals registered!" << endl;
        return;
    }

    cout << "\n=== Finding Nearest Hospital ===" << endl;
    cout << "User Location: (" << userLat << ", " << userLon << ")" << endl;

    double minDistance = 999999999.0;
    Hospital* nearestHospital = nullptr;

    for (int i = 0; i < hospitalCount; i++) {
        double dist = calculateDistance(userLat, userLon,
            hospitalArray[i]->getLatitude(),
            hospitalArray[i]->getLongitude());

        if (dist < minDistance) {
            minDistance = dist;
            nearestHospital = hospitalArray[i];
        }
    }

    if (nearestHospital != nullptr) {
        cout << "\nNearest Hospital Found!" << endl;
        cout << "Distance: " << (int)minDistance << " meters" << endl;
        nearestHospital->display();
    }
    cout << endl;
}

double MedicalSector::calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    double dx = lat2 - lat1;
    double dy = lon2 - lon1;
    return sqrt(dx * dx + dy * dy) * 111000;
}

void MedicalSector::displayStatistics() {
    cout << "\n========== MEDICAL SECTOR STATISTICS ==========" << endl;
    cout << "Total Hospitals: " << hospitalCount << endl;
    cout << "Total Doctors: " << doctorCount << endl;
    cout << "Total Patients: " << patientCount << endl;
    cout << "Total Pharmacies: " << pharmacyCount << endl;
    cout << "Total Medicines: " << medicineCount << endl;
    cout << "Hash Table Collisions (Medicine-Name): " << medicineHashByName->getCollisionCount() << endl;
    cout << "Hash Table Collisions (Medicine-Formula): " << medicineHashByFormula->getCollisionCount() << endl;
    cout << "===============================================\n" << endl;
}