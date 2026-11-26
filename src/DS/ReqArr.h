# pragma once

#include "../File_I/requestsData_I.h"
#include <iostream>
using namespace std;

// array sorted wrt reqtime of req and array will have the id of that req

class ReqArray {

    int* arr;
    int capacity;
    // next index in the array to execute, as arr not chanegs so we use a temp indx for tracking
    int nextIndex;

public:

    ReqArray() : arr(nullptr), capacity(0), nextIndex(0) {}

    ~ReqArray() {
        delete[] arr;
        arr = nullptr;
    }

    bool build(RequestData& REQ);

    // returns the id at nextIndex without advancing
    int peek();

    // advances the pointer past the current id
    void advance();

    bool isDone();

    int getCapacity();
};