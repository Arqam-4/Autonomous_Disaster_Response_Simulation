# pragma once

#include <iostream>
using namespace std;

// STACK IS BUILD ON LOC ID of Nodes so It will ret the id
// stack used by robot to reach to the final dest, stack is build by path given by dijxtra and capacity is number of locations
// Arr based Stack
class PathStack {
    int* arr;
    int capacity;
    int top;
public:

    PathStack() : arr(nullptr), capacity(0), top(-1) {}

    // top -1
    PathStack(int size) : arr(new int[size]), capacity(size), top(-1) {}


    ~PathStack() {
        delete[] arr;
        arr = nullptr;
    }

    void stackInsert(int locId);

    int stackDelete();

    int peek();

    void stackClean();

    bool isEmpty();
};