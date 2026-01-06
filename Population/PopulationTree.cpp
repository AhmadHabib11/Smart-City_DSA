#include "C:\Users\ahmed_nxwp15x\Desktop\Smart-City_DSA_Project\dsa_project\Population\PopulationTree.h"

// Start with empty sector list and optional citizen index
PopulationTree::PopulationTree(ChainingHashTable* index) : sectors(nullptr), citizenIndex(index) {}

// Free full sector list and nested lists
PopulationTree::~PopulationTree() {
    SectorNode* s = sectors;
    while (s) { SectorNode* ns = s->next; delete s; s = ns; }
}

// Find a sector by name (linear scan)
SectorNode* PopulationTree::findSector(const string& sectorName) const {
    for (SectorNode* s = sectors; s; s = s->next) if (s->name == sectorName) return s;
    return nullptr;
}

// Find a street in a sector (linear scan)
StreetNode* PopulationTree::findStreet(SectorNode* sec, const string& streetName) const {
    if (!sec) return nullptr;
    for (StreetNode* st = sec->streets; st; st = st->next) if (st->name == streetName) return st;
    return nullptr;
}

// Find a house in a street (linear scan)
HouseNode* PopulationTree::findHouse(StreetNode* st, const string& houseId) const {
    if (!st) return nullptr;
    for (HouseNode* h = st->houses; h; h = h->next) if (h->id == houseId) return h;
    return nullptr;
}

// Find a family in a house (linear scan)
FamilyNode* PopulationTree::findFamily(HouseNode* h, const string& familyId) const {
    if (!h) return nullptr;
    for (FamilyNode* f = h->families; f; f = f->next) if (f->id == familyId) return f;
    return nullptr;
}

// Add a sector (push at head). Return false if it exists.
bool PopulationTree::addSector(const string& sectorName) {
    if (findSector(sectorName)) return false;
    SectorNode* s = new SectorNode(sectorName);
    s->next = sectors;
    sectors = s;
    return true;
}

// Add a street under sector (create parent if needed). Push at head.
bool PopulationTree::addStreet(const string& sectorName, const string& streetName) {
    SectorNode* s = findSector(sectorName);
    if (!s) { s = new SectorNode(sectorName); s->next = sectors; sectors = s; }
    if (findStreet(s, streetName)) return false;
    StreetNode* st = new StreetNode(streetName);
    st->next = s->streets;
    s->streets = st;
    return true;
}

// Add a house under street (create parents if needed). Push at head.
bool PopulationTree::addHouse(const string& sectorName, const string& streetName, const string& houseId) {
    SectorNode* s = findSector(sectorName);
    if (!s) { s = new SectorNode(sectorName); s->next = sectors; sectors = s; }
    StreetNode* st = findStreet(s, streetName);
    if (!st) { st = new StreetNode(streetName); st->next = s->streets; s->streets = st; }
    if (findHouse(st, houseId)) return false;
    HouseNode* h = new HouseNode(houseId);
    h->next = st->houses;
    st->houses = h;
    return true;
}

// Add a family under house (create parents if needed). Push at head.
bool PopulationTree::addFamily(const string& sectorName, const string& streetName, const string& houseId, const string& familyId) {
    SectorNode* s = findSector(sectorName);
    if (!s) { s = new SectorNode(sectorName); s->next = sectors; sectors = s; }
    StreetNode* st = findStreet(s, streetName);
    if (!st) { st = new StreetNode(streetName); st->next = s->streets; s->streets = st; }
    HouseNode* h = findHouse(st, houseId);
    if (!h) { h = new HouseNode(houseId); h->next = st->houses; st->houses = h; }
    if (findFamily(h, familyId)) return false;
    FamilyNode* f = new FamilyNode(familyId);
    f->next = h->families;
    h->families = f;
    return true;
}

// Add a person under family (create parents if needed). Push at head.
// Also insert into external citizen hash table if available.
bool PopulationTree::addIndividual(const string& sectorName, const string& streetName, const string& houseId, const string& familyId, Citizen* person) {
    if (!person) return false;

    SectorNode* s = findSector(sectorName);
    if (!s) { addSector(sectorName); s = findSector(sectorName); }
    StreetNode* st = findStreet(s, streetName);
    if (!st) { addStreet(sectorName, streetName); st = findStreet(s, streetName); }
    HouseNode* h = findHouse(st, houseId);
    if (!h) { addHouse(sectorName, streetName, houseId); h = findHouse(st, houseId); }
    FamilyNode* f = findFamily(h, familyId);
    if (!f) { addFamily(sectorName, streetName, houseId, familyId); f = findFamily(h, familyId); }

    PersonNode* pn = new PersonNode(person);
    pn->next = f->people;
    f->people = pn;

    if (citizenIndex) citizenIndex->insert(person->cnic, (void*)person);
    return true;
}

// Report: counts children/adults/seniors by age
void PopulationTree::reportAgeDistribution() const {
    int child = 0, adult = 0, senior = 0;
    for (SectorNode* s = sectors; s; s = s->next)
        for (StreetNode* st = s->streets; st; st = st->next)
            for (HouseNode* h = st->houses; h; h = h->next)
                for (FamilyNode* f = h->families; f; f = f->next)
                    for (PersonNode* p = f->people; p; p = p->next) {
                        if (!p->person) continue;
                        int a = p->person->age;
                        if (a < 18) ++child; else if (a < 60) ++adult; else ++senior;
                    }
    cout << "Age Distribution: Children=" << child << ", Adults=" << adult << ", Seniors=" << senior << "\n";
}

// Report: prints each occupation line (simple summary)
void PopulationTree::reportOccupationSummary() const {
    cout << "Occupation Summary:\n";
    for (SectorNode* s = sectors; s; s = s->next)
        for (StreetNode* st = s->streets; st; st = st->next)
            for (HouseNode* h = st->houses; h; h = h->next)
                for (FamilyNode* f = h->families; f; f = f->next)
                    for (PersonNode* p = f->people; p; p = p->next)
                        if (p->person) cout << " - " << p->person->occupation << "\n";
}

// Report: counts male and female
void PopulationTree::reportGenderRatio() const {
    int male = 0, female = 0;
    for (SectorNode* s = sectors; s; s = s->next)
        for (StreetNode* st = s->streets; st; st = st->next)
            for (HouseNode* h = st->houses; h; h = h->next)
                for (FamilyNode* f = h->families; f; f = f->next)
                    for (PersonNode* p = f->people; p; p = p->next) {
                        if (!p->person) continue;
                        if (p->person->gender == "M") ++male; else if (p->person->gender == "F") ++female;
                    }
    cout << "Gender Ratio: M=" << male << " F=" << female << "\n";
}

// Report: counts houses and people
void PopulationTree::reportPopulationDensity() const {
    int houses = 0, people = 0;
    for (SectorNode* s = sectors; s; s = s->next)
        for (StreetNode* st = s->streets; st; st = st->next)
            for (HouseNode* h = st->houses; h; h = h->next) {
                ++houses;
                for (FamilyNode* f = h->families; f; f = f->next)
                    for (PersonNode* p = f->people; p; p = p->next) if (p->person) ++people;
            }
    cout << "Population Density: Houses=" << houses << " People=" << people << "\n";
}

// Print full tree in order: Sector -> Street -> House -> Family -> Person
void PopulationTree::printAll() const {
    for (SectorNode* s = sectors; s; s = s->next) {
        cout << "Sector: " << s->name << "\n";
        for (StreetNode* st = s->streets; st; st = st->next) {
            cout << "  Street: " << st->name << "\n";
            for (HouseNode* h = st->houses; h; h = h->next) {
                cout << "    House: " << h->id << "\n";
                for (FamilyNode* f = h->families; f; f = f->next) {
                    cout << "      Family: " << f->id << "\n";
                    for (PersonNode* p = f->people; p; p = p->next) {
                        if (p->person) cout << "        Person: " << p->person->name << " (" << p->person->cnic << ")\n";
                    }
                }
            }
        }
    }
}