#pragma once
#pragma once
#include <iostream>
using namespace std;


// simple stack implementation using array
// first in last out data structure
// used in bus class to store route history of bus stops

// Node for stack (can store any object via void*)

struct StackNode {
    void* value;
    StackNode() { value = nullptr; }
    StackNode(void* val) { value = val; }
};

class Stack {
private:
    StackNode* arr; 
    int capacity;
    int topIndex;

public:
    Stack(int size) {
        capacity = size;
        arr = new StackNode[capacity];
        topIndex = -1;
    }

    ~Stack() {
        delete[] arr; // deletes nodes only, not objects
    }

    void push(void* value) {
        if (topIndex == capacity - 1) {
            cout << "Stack Overflow\n";
            return;
        }
        topIndex++;
        arr[topIndex].value = value;
    }

    void* pop() {
        if (topIndex == -1) {
            cout << "Stack Underflow\n";
            return nullptr;
        }
        void* val = arr[topIndex].value;
        topIndex--;
        return val;
    }

    void* peek() {
        if (topIndex == -1) return nullptr;
        return arr[topIndex].value;
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    int size() {
        return topIndex + 1;
    }
};
