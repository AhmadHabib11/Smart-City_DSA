#pragma once
#include <iostream>
#include <string>
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\ChainingHashTable.h"
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\Population\Citizen.h"

using namespace std;

// Data structures used in this module:
// - Singly linked lists for all collections (students, subjects, faculties, classes, campuses, schools).
//   Each node has a 'next' pointer and is pushed at the head on insert.
// - External hash table (ChainingHashTable) to index citizens by CNIC (not owned here).

// A student entry inside a class (singly linked list)
struct StudentNode {
    Citizen* person;       // points to a Citizen; EducationTree does not own it
    StudentNode* next;     // next student in the class
    StudentNode(Citizen* p = nullptr) : person(p), next(nullptr) {}
};

// A subject entry owned by a faculty (singly linked list)
struct SubjectNode {
    string subject;        // subject name like "Math"
    SubjectNode* next;     // next subject for the same faculty
    SubjectNode(const string& s = "") : subject(s), next(nullptr) {}
};

// A faculty member placed under a school (singly linked list inside SchoolNode)
struct FacultyNode {
    Citizen* person;       // points to a Citizen for the teacher
    SubjectNode* subjects; // head of subject list taught by this faculty
    string campus;         // campus where this faculty works
    FacultyNode* next;     // next faculty in the school
    FacultyNode(Citizen* p = nullptr, const string& c = "") : person(p), subjects(nullptr), campus(c), next(nullptr) {}
    ~FacultyNode() {
        // free subject list
        SubjectNode* it = subjects;
        while (it) { SubjectNode* d = it; it = it->next; delete d; }
    }
};

// A school class (belongs to a campus; singly linked list inside SchoolNode)
struct ClassNode {
    string name;           // class name like "Grade 5" or "Math Class"
    string campus;         // campus where this class belongs
    StudentNode* students; // head of the students list
    ClassNode* next;       // next class in the school
    ClassNode(const string& n = "", const string& c = "") : name(n), campus(c), students(nullptr), next(nullptr) {}
    ~ClassNode() {
        // free student list
        StudentNode* it = students;
        while (it) { StudentNode* d = it; it = it->next; delete d; }
    }
};

// A campus of a school with optional coordinates (singly linked list inside SchoolNode)
struct CampusNode {
    string name;           // campus name like "G-10 Campus"
    float latitude;        // optional latitude
    float longitude;       // optional longitude
    CampusNode* next;      // next campus in the school
    CampusNode(const string& n = "", float lat = 0.0f, float lon = 0.0f) : name(n), latitude(lat), longitude(lon), next(nullptr) {}
};

// A school holds campuses, faculties and classes (each as a singly linked list)
struct SchoolNode {
    string name;           // school name
    float rankingScore;    // rating 0..5
    CampusNode* campuses;  // head of campus list
    FacultyNode* faculties;// head of faculty list
    ClassNode* classes;    // head of class list
    SchoolNode* next;      // next school in the tree
    SchoolNode(const string& n = "", float score = 0.0f)
        : name(n), rankingScore(score), campuses(nullptr), faculties(nullptr), classes(nullptr), next(nullptr) {
    }
    ~SchoolNode() {
        // free all campuses, faculties and classes for this school
        CampusNode* cIt = campuses;      while (cIt) { CampusNode* d = cIt; cIt = cIt->next; delete d; }
        FacultyNode* fIt = faculties;     while (fIt) { FacultyNode* d = fIt; fIt = fIt->next; delete d; }
        ClassNode* clsIt = classes;       while (clsIt) { ClassNode* d = clsIt; clsIt = clsIt->next; delete d; }
    }
};

// Tree of schools (top-level list of SchoolNode; singly linked list)
// This class manages the root list and provides operations to add/search/print.
class EducationTree {
private:
    SchoolNode* schools;                  // head of the schools list (singly linked list)
    ChainingHashTable* citizenIndex;      // external hash table for CNIC -> Citizen*

    // Find school by name (linear scan through schools list)
    SchoolNode* findSchool(const string& name) const;
    // Find class by name and campus inside one school (linear scan through classes list)
    ClassNode* findClass(SchoolNode* s, const string& cls, const string& campusName) const;
    // Check if campus exists inside a school (linear scan through campuses list)
    bool campusExists(SchoolNode* s, const string& campusName) const;

public:
    EducationTree(ChainingHashTable* index = nullptr);
    ~EducationTree();

    // Register a school with its rating (added at head of schools list)
    bool registerSchool(const string& schoolName, float rankingScore = 0);

    // Add a campus to a school (added at head of campuses list)
    bool addCampus(const string& schoolName, const string& campusName, float lat = 0.0f, float lon = 0.0f);

    // Add a class to a school at a campus (added at head of classes list)
    bool addClass(const string& schoolName, const string& className, const string& campusName);

    // Add a faculty to a school at a campus (added at head of faculties list)
    bool registerFaculty(const string& schoolName, Citizen* faculty, const string subjects[], int subjectCount, const string& campusName);

    // Add a student to a class at a campus (added at head of students list)
    bool registerStudent(const string& schoolName, const string& className, const string& campusName, Citizen* student);

    // Search schools that teach a subject (checks class names and faculty subjects)
    void searchSchoolsBySubjectPrint(const string& subject) const;

    // Print top k schools by rating (uses MinHeap in code-behind)
    void printTopKSchools(int k) const;

    // Find the nearest school campus to a location (compares squared distances)
    string findNearestSchool(float lat, float lon) const;

    // Print full tree (schools -> campuses, faculties, classes)
    void printAll() const;
};