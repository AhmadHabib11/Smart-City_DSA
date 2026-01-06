#pragma once
#pragma once
#include <iostream>
using namespace std;

// circular queue

// simple circular queue implementation using array
// cricular queue is used to manage passengers in a bus
// it is implemented using the formula (index + 1) % capacity to wrap around the array
// so its still first in first out like normal queue but more efficient in terms of space as wrapping around avoids shifting elements


// Node for queue
struct QueueNode {
    void* value;
    QueueNode() { value = nullptr; }
    QueueNode(void* val) { value = val; }
};

class CircularQueue {
private:
    QueueNode* arr;    
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    CircularQueue(int size) {
        capacity = size;
        arr = new QueueNode[capacity]; 
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    ~CircularQueue() {
        delete[] arr; // deletes nodes only, not objects
    }

    void enqueue(void* value) {
        if (count == capacity) {
            cout << "Queue Overflow\n";
            return;
        }
        rearIndex = (rearIndex + 1) % capacity;
        arr[rearIndex].value = value;
        count++;
    }

    void* dequeue() {
        if (count == 0) {
            cout << "Queue Underflow\n";
            return nullptr;
        }
        void* val = arr[frontIndex].value;
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return val;
    }

    void* front() {
        if (count == 0) return nullptr;
        return arr[frontIndex].value;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == capacity;
    }

    int size() {
        return count;
    }
};
