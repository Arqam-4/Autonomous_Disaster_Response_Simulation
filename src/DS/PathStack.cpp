#include "PathStack.h"

using namespace std;

void PathStack::stackInsert(int locId) {
    stackInsert(locId, -1, 0);
}

void PathStack::stackInsert(int locId, int connId, int cost) {

    // array is full
    if (top == capacity - 1) {
        cout << "Path stack is full" << endl;
        return;
    }

    // normal case
    top++;
    arr[top] = locId;
    connArr[top] = connId;
    costArr[top] = cost;
}

int PathStack::getTopConnection() {
    if (top == -1) {
        return -1;
    }
    return connArr[top];
}

int PathStack::getTopCost() {
    if (top == -1) {
        return 0;
    }
    return costArr[top];
}

int PathStack::peek() {

    // empty stack, -1 means nothing to read
    if (top == -1) {
        return -1;
    }

    // reads the top value, does not remove it
    return arr[top];
}

int PathStack::stackDelete() {

    // empty stack
    if (top == -1) {
        return -1;
    }

    // normal case, return loc id
    int data = arr[top];
    top--;
    return data;
}

void PathStack::stackClean() {
    top = -1;
}

bool PathStack::isEmpty() {
    if (top == -1) {
        return 1;
    }
    return 0;
}