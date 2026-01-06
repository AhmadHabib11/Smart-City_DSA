#pragma once
#include <iostream>
#include <string>
using namespace std;

class Patient {
private:
    string patientID;
    string name;
    int age;
    string disease;
    string assignedDoctorID;
    string hospitalID;
    bool isEmergency;

public:
    Patient();
    Patient(string id, string n, int a, string dis, string hospID, bool emergency = false);

    // Getter functions 
    string getPatientID() const;
    string getName() const;
    int getAge() const;
    string getDisease() const;
    string getAssignedDoctorID() const;
    string getHospitalID() const;
    bool getEmergencyStatus() const;

    // Setter functions
    void setPatientID(string id);
    void setName(string n);
    void setAge(int a);
    void setDisease(string d);
    void setAssignedDoctorID(string id);
    void setHospitalID(string h);
    void setEmergencyStatus(bool e);

    void display() const;
};