#pragma once
#include <iostream>
#include <string>
using namespace std;

class Doctor {
private:
    string doctorID;
    string name;
    string specialization;
    string hospitalID;
    string phoneNumber;
    bool isAvailable;

public:
    Doctor();
    Doctor(string id, string n, string spec, string hospID, string phone);

    // Getter functions 
    string getDoctorID() const;
    string getName() const;
    string getSpecialization() const;
    string getHospitalID() const;
    string getPhoneNumber() const;
    bool getAvailability() const;

    // Setter functions 
    void setDoctorID(string id);
    void setName(string n);
    void setSpecialization(string s);
    void setHospitalID(string h);
    void setPhoneNumber(string p);
    void setAvailability(bool a);

    void display() const;
};