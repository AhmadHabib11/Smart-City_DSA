#include "Patient.h"

Patient::Patient() {
    patientID = "";
    name = "";
    age = 0;
    disease = "";
    assignedDoctorID = "";
    hospitalID = "";
    isEmergency = false;
}

Patient::Patient(string id, string n, int a, string dis, string hospID, bool emergency) {
    patientID = id;
    name = n;
    age = a;
    disease = dis;
    assignedDoctorID = "";
    hospitalID = hospID;
    isEmergency = emergency;
}

string Patient::getPatientID() const {
    return patientID;
}

string Patient::getName() const {
    return name;
}

int Patient::getAge() const {
    return age;
}

string Patient::getDisease() const {
    return disease;
}

string Patient::getAssignedDoctorID() const {
    return assignedDoctorID;
}

string Patient::getHospitalID() const {
    return hospitalID;
}

bool Patient::getEmergencyStatus() const {
    return isEmergency;
}

void Patient::setPatientID(string id) {
    patientID = id;
}

void Patient::setName(string n) {
    name = n;
}

void Patient::setAge(int a) {
    age = a;
}

void Patient::setDisease(string d) {
    disease = d;
}

void Patient::setAssignedDoctorID(string id) {
    assignedDoctorID = id;
}

void Patient::setHospitalID(string h) {
    hospitalID = h;
}

void Patient::setEmergencyStatus(bool e) {
    isEmergency = e;
}

void Patient::display() const {
    cout << "Patient: " << name << " (ID: " << patientID << ")" << " | Age: " << age  << " | Disease: " << disease << " | Hospital: " << hospitalID << " | Emergency: " << (isEmergency ? "YES" : "NO");

    if (assignedDoctorID != "") {
        cout << " | Doctor: " << assignedDoctorID;
    }
    cout << endl;
}