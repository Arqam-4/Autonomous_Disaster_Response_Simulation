// humaize the .h and .cpp aslo do add it in the code you just have build it imp it in the respecitive DS
#pragma once

#include "../File_I/requestsData_I.h"
#include <iostream>
using namespace std;

// min heap, made from req ids, use urgency, report_time & id to prioritize
// position array tracks where each id sits in the heap array

class minHeap {

    int* heapArr; 
    int* posArr;  
    int capacity; 
    int heapSize; 

    // helpers
    bool checkPriority(int idA, int idB, RequestData& REQ); 

    void swapItems(int i, int j);           
    void siftUp(int index, RequestData& REQ);
    void siftDown(int index, RequestData& REQ);

public:

    minHeap() : heapArr(nullptr), posArr(nullptr), capacity(0), heapSize(0) {}

    ~minHeap() {
        delete[] heapArr;
        delete[] posArr;
        heapArr = nullptr;
        posArr = nullptr;
    }

    bool build(RequestData& REQ);           // allocates arrays, all slots start empty

    void insert(int id, RequestData& REQ);

    int extractTop(RequestData& REQ);       // removes and returns the top id, -1 if empty

    int peek();                             // returns top id without removing, -1 if empty

    void updateUrgency(int id, RequestData& REQ); // called after SET_URGENCY on a PENDING request

    bool isEmpty();

    int getSize();
};
