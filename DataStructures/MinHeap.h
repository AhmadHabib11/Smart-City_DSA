#pragma once
#include <iostream>
#include <string>
using namespace std;


// MinHeap node structure
// key: priority (distance)
// value: associated value (stop ID)
// used in Dijkstra's algorithm
// for efficient retrieval of minimum distance stop
// during shortest path calculations
// smaller key = higher priority

// so basically , this minheap is used in dijkstra to always get the stop with minimum distance efficiently
// as minheap contains the smallest key at the root (at the top)
// it returns the smallest value at the top when we call extractMin()
// heapifyup means moving smaller keys up the tree
// heapifydown means moving larger keys down the tree



struct MinHeapNode {
    int key;
    int value;
    MinHeapNode() {
        key = 0;
        value = 0;
    }
    MinHeapNode(int k, int v) {
        key = k;
        value = v;
    }
};

class MinHeap {
public:
    MinHeapNode* heap;  // array storing the heap
    int capacity;   // max size
	int size;   // curr number of elements

    MinHeap(int cap) {
        capacity = cap;
        size = 0;
        heap = new MinHeapNode[capacity];
    }

    ~MinHeap() {
        delete[] heap;
    }

    int parent(int i) {
        return (i - 1) / 2;
    }

    int leftChild(int i) {
        return 2 * i + 1;
    }

    int rightChild(int i) {
        return 2 * i + 2;
    }

    void swapNodes(int i, int j) {
        MinHeapNode temp;
        temp.key = heap[i].key;
        temp.value = heap[i].value;

        heap[i].key = heap[j].key;
        heap[i].value = heap[j].value;

        heap[j].key = temp.key;
        heap[j].value = temp.value;
    }



	// moves a node up the tree until the heap property is satisfied
	// moving the smaller keys up
    // used after inserting a new element
    void heapifyUp(int index) {
        while (index > 0 && heap[parent(index)].key > heap[index].key) {
            swapNodes(index, parent(index));
            index = parent(index);
        }
    }
	// moves a node down the tree until the heap property is satisfied
    // used after removing the root element
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);

        if (left < size && heap[left].key < heap[smallest].key) {
            smallest = left;
        }

        if (right < size && heap[right].key < heap[smallest].key) {
            smallest = right;
        }

        if (smallest != index) {
            swapNodes(index, smallest);
            heapifyDown(smallest);
        }
    }
    
    // adding a new element at the end of the array
	// then heapifying up to maintain the correct position
    void insertKey(int key, int value) {
        if (size >= capacity) {
            cout << "Heap is full!" << endl;
            return;
        }
        heap[size] = MinHeapNode(key, value);
        heapifyUp(size);
        size++;
    }

	// removing the root element (minimum key)
	// replacing it with the last element
	// then heapifying down to maintain the correct position
    void removeKey() {
        if (isEmpty()) {
            cout << "Heap is empty!" << endl;
            return;
        }
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
    }

    MinHeapNode extractMin() {
        if (isEmpty()) {
            return MinHeapNode(-1, -1);
        }

        MinHeapNode root = heap[0];

        // Move last node to root position
        heap[0] = heap[size - 1];
        size--;

        // Restore heap property
        heapifyDown(0);

        return root;
    }


    int topKey() {
        if (isEmpty()) {
            return -1;
        }
        return heap[0].key;
    }

    int topValue() {
        if (isEmpty()) {
            return -1;
        }
        return heap[0].value;
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    void printHeap() {
        cout << "MinHeap contents (key:value): ";
        for (int i = 0; i < size; i++) {
            cout << heap[i].key << ":" << heap[i].value << " ";
        }
        cout << endl;
    }
};