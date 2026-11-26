#include "ReqArr.h"

bool ReqArray::build(RequestData& REQ) {

    // set capcity
    capacity = REQ.getRequestCount();

    // EXCEPTION: no reqs if got loaded
    if (capacity <= 0) {
        cout << "No requests to build array from" << endl;
        return 0;
    }

    // n slots for n reqs
    arr = new int[capacity];

    for (int i = 0; i < capacity; i++) {
        // Fill the array unsorted by the ids of reqs
        arr[i] = REQ.getRequestData()[i + 1].getId();
    }

    // the sorting will be done only if req data gets changes
    // sort by report time (insersion sort), if equal time, do wrt file order
    for (int i = 1; i < capacity; i++) {
        int key = arr[i];
        int keyTime = REQ.getRequestData()[key].getReportTime();
        int j;
        // sorting by report time 
        for (j = i - 1; j >= 0 && REQ.getRequestData()[arr[j]].getReportTime() > keyTime; j--) {
            arr[j + 1] = arr[j];
        }
        arr[j + 1] = key;
    }

    return 1;
}

int ReqArray::peek() {

    // if all requests been completed
    if (nextIndex >= capacity) {
        return -1;
    }

    // normal case
    return arr[nextIndex];
}

void ReqArray::advance() {

    // goto next index
    if (nextIndex < capacity) {
        nextIndex++;
    }
}

bool ReqArray::isDone() {
    // check, are all req completed
    return nextIndex >= capacity;
}

int ReqArray::getCapacity() {
    return capacity;
}