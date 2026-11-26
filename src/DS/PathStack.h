# pragma once

#include <iostream>
using namespace std;

// STACK IS BUILD ON LOC ID of Nodes so It will ret the id
// stack used by robot to reach to the final dest, stack is build by path given by dijxtra and capacity is number of locations
// Arr based Stack
class PathStack {
    int* arr;
    int* connArr;
    int* costArr;
    int capacity;
    int top;
public:

    PathStack() : arr(nullptr), connArr(nullptr), costArr(nullptr), capacity(0), top(-1) {}

    // top -1
    PathStack(int size) : arr(new int[size]), connArr(new int[size]), costArr(new int[size]), capacity(size), top(-1) {}


    ~PathStack() {
        delete[] arr;
        delete[] connArr;
        delete[] costArr;
        arr = nullptr;
        connArr = nullptr;
        costArr = nullptr;
    }

    PathStack(const PathStack& other) : arr(nullptr), connArr(nullptr), costArr(nullptr), capacity(0), top(-1) {
        *this = other;
    }

    PathStack& operator=(const PathStack& other) {
        if (this == &other) {
            return *this;
        }

        delete[] arr;
        delete[] connArr;
        delete[] costArr;
        arr = nullptr;
        connArr = nullptr;
        costArr = nullptr;
        capacity = other.capacity;
        top = other.top;

        if (capacity > 0) {
            arr = new int[capacity];
            connArr = new int[capacity];
            costArr = new int[capacity];
            for (int i = 0; i <= top; i++) {
                arr[i] = other.arr[i];
                connArr[i] = other.connArr[i];
                costArr[i] = other.costArr[i];
            }
        }
        return *this;
    }

    void stackInsert(int locId);

    void stackInsert(int locId, int connId, int cost);

    int getTopConnection();

    int getTopCost();

    int stackDelete();

    int peek();

    void stackClean();

    bool isEmpty();
    int getSize() const { return top + 1; }
};