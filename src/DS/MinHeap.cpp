#include "MinHeap.h"

// helpers

// is idA lower key than idB?
// chck by urgency first then reptime then by id
bool minHeap::checkPriority(int idA, int idB, RequestData& REQ) {

    int k1A = 6 - REQ.getRequestData()[idA].getUrgency();
    int k1B = 6 - REQ.getRequestData()[idB].getUrgency();

    // if urgency keys differ, decide here, else fall to next key
    if (k1A != k1B)
        return k1A < k1B;

    int k2A = REQ.getRequestData()[idA].getReportTime();
    int k2B = REQ.getRequestData()[idB].getReportTime();

    // if report times differ, decide here, else fall to id
    if (k2A != k2B)
        return k2A < k2B;

    return idA < idB;
}


bool minHeap::isEmpty() {
    return heapSize == 0;
}

int minHeap::getSize() {
    return heapSize;
}

// swap th elements and presnerve posArr also 
void minHeap::swapItems(int i, int j) {

    // swap of minheap
    int tempId = heapArr[i];
    heapArr[i] = heapArr[j];
    heapArr[j] = tempId;

    // update position array
    posArr[heapArr[i]] = i;
    posArr[heapArr[j]] = j;
}

// move item to next index unless correct minheap. used when an element added

void minHeap::siftUp(int index, RequestData& REQ) {

    while (index > 0) {
        int parent = (index - 1) / 2;
        // cmp the parent and child in heap
        if (checkPriority(heapArr[index], heapArr[parent], REQ)) {
            swapItems(index, parent);
            index = parent;
        }
        else {
            break;
        }
    }
}

// move item to prev index unless correct min heap, used when dletion in heap occurs

void minHeap::siftDown(int index, RequestData& REQ) {

    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;
        // cmp wiht both chlids and see if it deserves shifting
        if (left < heapSize && checkPriority(heapArr[left], heapArr[highest], REQ))
            highest = left;

        if (right < heapSize && checkPriority(heapArr[right], heapArr[highest], REQ))
            highest = right;

        // if swap desrved swap by teh desrving child out of both
        if (highest != index) {
            swapItems(index, highest);
            index = highest;
        }
        // if no swap deserved
        else break;
    }
}

// public functions

bool minHeap::build(RequestData& REQ) {

    capacity = REQ.getRequestCount();

    if (capacity <= 0) {
        cout << "No requests to build heap from" << endl;
        return 0;
    }

    heapArr = new int[capacity];

    // skiping 0 as id st from 1
    posArr = new int[capacity + 1];

    // setting flag for ids as not in heap
    for (int i = 0; i <= capacity; i++) {
        posArr[i] = -1;
    }

    heapSize = 0;
    return 1;
}

void minHeap::insert(int id, RequestData& REQ) {

    // heap is full
    if (heapSize == capacity) {
        cout << "Heap is full" << endl;
        return;
    }

    // place at the end
    heapArr[heapSize] = id;
    posArr[id] = heapSize;
    heapSize++;

    // move it up to its correct position
    siftUp(heapSize - 1, REQ);
}

int minHeap::extractTop(RequestData& REQ) {

    if (heapSize == 0) {
        return -1;
    }

    int topId = heapArr[0];

    // mark as not in heap
    posArr[topId] = -1;

    // move last item to top and update its position
    heapSize--;
    if (heapSize > 0) {
        heapArr[0] = heapArr[heapSize];
        posArr[heapArr[0]] = 0;
        siftDown(0, REQ);
    }

    return topId;
}

int minHeap::peek() {

    if (heapSize == 0) {
        return -1;
    }

    return heapArr[0];
}

void minHeap::updateUrgency(int id, RequestData& REQ) {

    // id is not in the heap
    if (posArr[id] == -1) {
        return;
    }

    int index = posArr[id];

    // urgency changed, so try both directions
    // only one will actually move it
    siftUp(index, REQ);
    siftDown(posArr[id], REQ);
}