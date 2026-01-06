#include "Doctor.h"

Doctor::Doctor() {
    doctorID = "";
    name = "";
    specialization = "";
    hospitalID = "";
    phoneNumber = "";
    isAvailable = true;
}

Doctor::Doctor(string id, string n, string spec, string hospID, string phone) {
    doctorID = id;
    name = n;
    specialization = spec;
    hospitalID = hospID;
    phoneNumber = phone;
    isAvailable = true;
}

string Doctor::getDoctorID() const {
    return doctorID;
}

string Doctor::getName() const {
    return name;
}

string Doctor::getSpecialization() const {
    return specialization;
}

string Doctor::getHospitalID() const {
    return hospitalID;
}

string Doctor::getPhoneNumber() const {
    return phoneNumber;
}

bool Doctor::getAvailability() const {
    return isAvailable;
}

void Doctor::setDoctorID(string id) {
    doctorID = id;
}

void Doctor::setName(string n) {
    name = n;
}

void Doctor::setSpecialization(string s) {
    specialization = s;
}

void Doctor::setHospitalID(string h) {
    hospitalID = h;
}

void Doctor::setPhoneNumber(string p) {
    phoneNumber = p;
}

void Doctor::setAvailability(bool a) {
    isAvailable = a;
}

void Doctor::display() const {
    cout << "Dr. " << name << " (ID: " << doctorID << ")"  << " | Specialization: " << specialization  << " | Hospital: " << hospitalID << " | Phone: " << phoneNumber << " | Status: " << (isAvailable ? "Available" : "Busy") << endl;
}