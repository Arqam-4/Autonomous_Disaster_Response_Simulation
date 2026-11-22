#include "PathStack.h"

using namespace std;

void PathStack::stackInsert(int locId) {

    // array is full
    if (top == capacity - 1) {
        cout << "Path stack is full" << endl;
        return;
    }

    // normal case
    top++;
    arr[top] = locId;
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