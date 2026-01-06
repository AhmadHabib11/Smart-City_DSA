#pragma once

#include <string>
#include <iostream>

using namespace std;

// Simple holder for a person's basic demographic data.
// The trees in this project store pointers to Citizen but do not own them.
// Latitude/longitude were removed because citizens no longer need location here.
struct Citizen {
    string name;       // full name
    string cnic;       // national ID (used as unique key in hash index)
    int age;           // years
    string gender;     // "M", "F", or other string
    string occupation; // free-form occupation label

    // Default-initialized citizen (safe empty state)
    Citizen()
        : name(""),
          cnic(""),
          age(0),
          gender(""),
          occupation("")
    {
    }

    // Convenience constructor used across the project.
    Citizen(const string& n,
            const string& id,
            int a,
            const string& g,
            const string& occ)
        : name(n),
          cnic(id),
          age(a),
          gender(g),
          occupation(occ)
    {
    }
};