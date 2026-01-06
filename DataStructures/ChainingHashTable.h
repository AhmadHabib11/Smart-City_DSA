#pragma once
#include <iostream>
#include <string>
using namespace std;



// we have an array and each index of array contains a linkedlist head
// hash ftn returns the value of index on which we have to insert a value
// if collision occurs , that value is simply added to the linked list at that index

// in transport case for example
// when we add a bus eg bus10, hash ftn returns an index , eg 5, through the formula below
//             hash = (hash * p + key[i]) % capacity;
// so we go to index 5 and insert bus10 there
// if another bus eg bus20 comes and hash ftn again returns index 5
// we simply add bus20 to the linked list at index 5

// in our project , we choose 31 as the polynomial base for the hash function
// as it is a prime number , which means less collisions generally
// and also it is an odd number , which is better for distribution
// we didnt choose any other prime number eg 7 bcz it would give very concentrated indexes and collisions would occure more frequently as compared to 31

// Node for linked list (chaining)
struct HashNode {
    string key;          // key (example: "bus10")
    void* value;         // generic pointer to object
    HashNode* next;

    HashNode() {
        key = "";
        value = nullptr;
        next = nullptr;
    }

    HashNode(string k, void* v) {
        key = k;
        value = v;
        next = nullptr;
    }
};

class ChainingHashTable {
private:
    HashNode* table;   // array of dummy head nodes
    int capacity;
    int collisionCount;

public:

    ChainingHashTable(int cap) {
        capacity = cap;
        collisionCount = 0;
        table = new HashNode[capacity];   // dummy heads

        // initialize dummy heads properly
        for (int i = 0; i < capacity; i++) {
            table[i].key = "";
            table[i].value = nullptr;
            table[i].next = nullptr;
        }
    }

    ~ChainingHashTable() {
        for (int i = 0; i < capacity; i++) {
            HashNode* curr = table[i].next;
            while (curr != nullptr) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;     // deletes actual nodes
            }
        }

        delete[] table; // delete dummy heads
    }

    // Polynomial rolling hash
    int hashFunction(const string& key) {
        long long hash = 0;
        long long p = 31;

        for (int i = 0; key[i] != '\0'; i++) {
            hash = (hash * p + key[i]) % capacity;
        }

        return (int)hash;
    }

    // Insert key-value into hash table
    void insert(string key, void* value) {
        int index = hashFunction(key);

        HashNode* head = &table[index];

        // if no node exists yet — simple insert
        if (head->next == nullptr) {
            head->next = new HashNode(key, value);
            return;
        }

        // key exists? update it (NO collision)
        HashNode* curr = head->next;
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value;  // update existing key
                return;
            }
            curr = curr->next;
        }

        // collision AND new insert
        collisionCount++;

        // insert at beginning (O(1))
        HashNode* newNode = new HashNode(key, value);
        newNode->next = head->next;
        head->next = newNode;
    }

    // Search by key
    void* search(string key) {
        int index = hashFunction(key);
        HashNode* curr = table[index].next;

        while (curr != nullptr) {
            if (curr->key == key)
                return curr->value;
            curr = curr->next;
        }

        return nullptr;
    }

    // Remove a key
    void remove(string key) {
        int index = hashFunction(key);

        HashNode* prev = &table[index];
        HashNode* curr = prev->next;

        while (curr != nullptr) {
            if (curr->key == key) {
                prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    // Show hash table contents
    void display() {
        for (int i = 0; i < capacity; i++) {
            cout << i << ": ";
            HashNode* curr = table[i].next;

            while (curr != nullptr) {
                cout << "[" << curr->key << "] -> ";
                curr = curr->next;
            }
            cout << "nullptr\n";
        }
    }

    int getCollisionCount() {
        return collisionCount;
    }
};
