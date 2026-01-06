#include "EducationTree.h"
#include <iostream>
#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\DataStructures\MinHeap.h"
using namespace std;


// Simple squared distance for comparisons (no math library)
// Used for nearest campus search
static double squaredDist(double lat1, double lon1, double lat2, double lon2) {
    double dx = lat1 - lat2, dy = lon1 - lon2;
    return dx * dx + dy * dy;
}

// Tree root starts empty. Holds a singly linked list of schools.
// Also keeps a pointer to the external citizen hash table.
EducationTree::EducationTree(ChainingHashTable* index) : schools(nullptr), citizenIndex(index) {}

// Free the whole school list with its nested lists
EducationTree::~EducationTree() {
    SchoolNode* s = schools;
    while (s) { SchoolNode* nxt = s->next; delete s; s = nxt; }
}

// Find a school by name (linear scan of schools list)
SchoolNode* EducationTree::findSchool(const string& name) const {
    for (SchoolNode* s = schools; s; s = s->next) if (s->name == name) return s;
    return nullptr;
}

// Check if a campus exists in a school (linear scan of campuses list)
bool EducationTree::campusExists(SchoolNode* s, const string& campusName) const {
    if (!s) return false;
    for (CampusNode* c = s->campuses; c; c = c->next) if (c->name == campusName) return true;
    return false;
}

// Find a class by name and campus in a school (linear scan of classes list)
ClassNode* EducationTree::findClass(SchoolNode* s, const string& cls, const string& campusName) const {
    if (!s) return nullptr;
    for (ClassNode* c = s->classes; c; c = c->next)
        if (c->name == cls && (campusName.empty() || c->campus == campusName)) return c;
    return nullptr;
}

// Add a school (push at head of schools list). Rating clamped to [0,5].
bool EducationTree::registerSchool(const string& schoolName, float rankingScore) {
    if (rankingScore < 0.0f) rankingScore = 0.0f;
    else if (rankingScore > 5.0f) rankingScore = 5.0f;
    if (findSchool(schoolName)) return false;
    SchoolNode* s = new SchoolNode(schoolName, rankingScore);
    s->next = schools;
    schools = s;
    return true;
}

// Add a campus (push at head of campus list). Creates school if missing.
// Uses singly linked list insertion.
bool EducationTree::addCampus(const string& schoolName, const string& campusName, float lat, float lon) {
    SchoolNode* s = findSchool(schoolName);
    if (!s) { s = new SchoolNode(schoolName, 0); s->next = schools; schools = s; }
    for (CampusNode* it = s->campuses; it; it = it->next) if (it->name == campusName) return false;
    CampusNode* c = new CampusNode(campusName, lat, lon);
    c->next = s->campuses;
    s->campuses = c;
    return true;
}

// Add a class at a campus (push at head of classes list)
bool EducationTree::addClass(const string& schoolName, const string& className, const string& campusName) {
    SchoolNode* s = findSchool(schoolName);
    if (!s) return false;
    if (!campusExists(s, campusName)) return false;
    for (ClassNode* it = s->classes; it; it = it->next)
        if (it->name == className && it->campus == campusName) return false;
    ClassNode* c = new ClassNode(className, campusName);
    c->next = s->classes;
    s->classes = c;
    return true;
}

// Add a faculty with subjects at a campus (push at head of faculties list)
bool EducationTree::registerFaculty(const string& schoolName, Citizen* faculty, const string subjects[], int subjectCount, const string& campusName) {
    if (!faculty || campusName.empty()) return false;
    SchoolNode* s = findSchool(schoolName);
    if (!s || !campusExists(s, campusName)) return false;

    FacultyNode* f = new FacultyNode(faculty, campusName);
    for (int i = 0; i < subjectCount; ++i) {
        SubjectNode* sn = new SubjectNode(subjects[i]);
        sn->next = f->subjects;
        f->subjects = sn;
    }
    f->next = s->faculties;
    s->faculties = f;

    if (citizenIndex) citizenIndex->insert(faculty->cnic, (void*)faculty);
    return true;
}

// Add a student to a class at a campus (push at head of students list)
bool EducationTree::registerStudent(const string& schoolName, const string& className, const string& campusName, Citizen* student) {
    if (!student) return false;
    SchoolNode* s = findSchool(schoolName);
    if (!s || !campusExists(s, campusName)) return false;
    ClassNode* cls = findClass(s, className, campusName);
    if (!cls) return false;

    StudentNode* st = new StudentNode(student);
    st->next = cls->students;
    cls->students = st;

    if (citizenIndex) citizenIndex->insert(student->cnic, (void*)student);
    return true;
}

// Helpers for case-insensitive matching of subject names and class names
static string trimStr(const string& in) {
    size_t b = 0, e = in.size();
    while (b < e && (in[b] == ' ' || in[b] == '\t' || in[b] == '\r' || in[b] == '\n')) ++b;
    while (e > b && (in[e - 1] == ' ' || in[e - 1] == '\t' || in[e - 1] == '\r' || in[e - 1] == '\n')) --e;
    return in.substr(b, e - b);
}
static bool containsIgnoreCase(string h, string n) {
    h = trimStr(h); n = trimStr(n);
    if (n.empty()) return false;
    for (size_t i = 0; i < h.size(); ++i) if (h[i] >= 'A' && h[i] <= 'Z') h[i] = char(h[i] - 'A' + 'a');
    for (size_t i = 0; i < n.size(); ++i) if (n[i] >= 'A' && n[i] <= 'Z') n[i] = char(n[i] - 'A' + 'a');
    if (n.size() > h.size()) return false;
    for (size_t i = 0; i + n.size() <= h.size(); ++i) {
        bool ok = true;
        for (size_t j = 0; j < n.size(); ++j) if (h[i + j] != n[j]) { ok = false; break; }
        if (ok) return true;
    }
    return false;
}

// Print schools that match a subject by either class name or faculty subjects
// Scans singly linked lists in each school
void EducationTree::searchSchoolsBySubjectPrint(const string& subject) const {
    string q = trimStr(subject);
    bool any = false;

    for (SchoolNode* s = schools; s; s = s->next) {
        bool match = false;

        // check class names
        for (ClassNode* c = s->classes; c && !match; c = c->next)
            if (containsIgnoreCase(c->name, q)) { cout << s->name << "\n"; match = true; any = true; }

        // check faculty subjects
        for (FacultyNode* f = s->faculties; f && !match; f = f->next)
            for (SubjectNode* sn = f->subjects; sn && !match; sn = sn->next)
                if (containsIgnoreCase(sn->subject, q)) { cout << s->name << "\n"; match = true; any = true; }
    }

    if (!any) cout << "No schools found teaching subject: " << subject << "\n";
}

// Print top K schools by rating using MinHeap (array of pointers + heap of keys)
void EducationTree::printTopKSchools(int k) const {
    if (k <= 0) return;
    int total = 0;
    for (SchoolNode* s = schools; s; s = s->next) ++total;
    if (total == 0) { cout << "No schools registered.\n"; return; }

    SchoolNode** arr = new SchoolNode * [total];
    int idx = 0; for (SchoolNode* s = schools; s; s = s->next) arr[idx++] = s;

    MinHeap heap(total);
    for (int i = 0; i < total; ++i) {
        int key = (int)(-arr[i]->rankingScore * 100); // negative to get max via min-heap
        heap.insertKey(key, i);                      // heap value is array index
    }

    int printed = 0, limit = (k < total) ? k : total;
    while (!heap.isEmpty() && printed < limit) {
        MinHeapNode m = heap.extractMin();
        if (m.value < 0) break;
        int i = m.value;
        float score = -(float)m.key / 100.0f;
        cout << (printed + 1) << ") " << arr[i]->name << " [score=" << score << "]\n";
        ++printed;
    }
    delete[] arr;
}

// Find nearest campus and return "School (Campus)"
// Scans all campuses in the singly linked lists.
string EducationTree::findNearestSchool(float lat, float lon) const {
    bool found = false; double best = 0.0; string name;

    for (SchoolNode* s = schools; s; s = s->next)
        for (CampusNode* c = s->campuses; c; c = c->next) {
            double d = squaredDist(lat, lon, c->latitude, c->longitude);
            if (!found || d < best) { found = true; best = d; name = s->name + " (" + c->name + ")"; }
        }

    if (found) return name;
    for (SchoolNode* s = schools; s; s = s->next) if (s->campuses) return s->name + " (" + s->campuses->name + ")";
    return string();
}

// Print full tree: school -> campuses, faculties (with subjects) and classes (with student count)
void EducationTree::printAll() const {
    for (SchoolNode* s = schools; s; s = s->next) {
        cout << "School: " << s->name << " [score=" << s->rankingScore << "]\n";

        for (CampusNode* c = s->campuses; c; c = c->next)
            cout << "  Campus: " << c->name << " (" << c->latitude << ", " << c->longitude << ")\n";

        for (FacultyNode* f = s->faculties; f; f = f->next) {
            cout << "  Faculty: " << (f->person ? f->person->name : "unknown");
            if (!f->campus.empty()) cout << " (campus: " << f->campus << ")";
            cout << " Subjects: ";
            bool first = true;
            for (SubjectNode* sn = f->subjects; sn; sn = sn->next) { if (!first) cout << ", "; cout << sn->subject; first = false; }
            cout << "\n";
        }

        for (ClassNode* c = s->classes; c; c = c->next) {
            int count = 0; for (StudentNode* st = c->students; st; st = st->next) ++count;
            cout << "  Class: " << c->name << " (campus: " << c->campus << ") Students: " << count << "\n";
        }
    }
}