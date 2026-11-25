#include "RequestQueue.h"

RequestQueue::RequestQueue(RequestData& requestData) : requests(requestData) {
    capacity = requests.getRequestCount();
    size = 0;
    heap = new int[capacity + 1];
    position = new int[capacity + 1];

    for (int i = 0; i <= capacity; i++) {
        heap[i] = 0;
        position[i] = -1;
    }
}

RequestQueue::~RequestQueue() {
    delete[] heap;
    delete[] position;
}

// The request that must be served first is "before" the others:
// higher urgency first, then earlier report time, then smaller id.
bool RequestQueue::isBefore(int firstId, int secondId) const {
    RequestBlock* requestArray = requests.getRequestData();

    int firstKey = 6 - requestArray[firstId].getUrgency();
    int secondKey = 6 - requestArray[secondId].getUrgency();
    if (firstKey != secondKey) {
        return firstKey < secondKey;
    }

    int firstTime = requestArray[firstId].getReportTime();
    int secondTime = requestArray[secondId].getReportTime();
    if (firstTime != secondTime) {
        return firstTime < secondTime;
    }

    return firstId < secondId;
}

void RequestQueue::swapItems(int firstIndex, int secondIndex) {
    int temp = heap[firstIndex];
    heap[firstIndex] = heap[secondIndex];
    heap[secondIndex] = temp;

    position[heap[firstIndex]] = firstIndex;
    position[heap[secondIndex]] = secondIndex;
}

void RequestQueue::moveUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (!isBefore(heap[index], heap[parent])) {
            break;
        }

        swapItems(index, parent);
        index = parent;
    }
}

void RequestQueue::moveDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int best = index;

        if (left < size && isBefore(heap[left], heap[best])) {
            best = left;
        }
        if (right < size && isBefore(heap[right], heap[best])) {
            best = right;
        }

        if (best == index) {
            break;
        }

        swapItems(index, best);
        index = best;
    }
}

bool RequestQueue::insert(int requestId) {
    if (requestId < 1 || requestId > capacity) {
        return false;
    }
    if (contains(requestId)) {
        return false;
    }

    heap[size] = requestId;
    position[requestId] = size;
    size++;
    moveUp(size - 1);
    return true;
}

int RequestQueue::extractTop() {
    if (size == 0) {
        return -1;
    }

    int topId = heap[0];
    swapItems(0, size - 1);
    position[topId] = -1;
    size--;
    moveDown(0);
    return topId;
}

bool RequestQueue::contains(int requestId) const {
    if (requestId < 1 || requestId > capacity) {
        return false;
    }
    return position[requestId] != -1;
}

void RequestQueue::updateUrgency(int requestId) {
    if (!contains(requestId)) {
        return;
    }

    moveUp(position[requestId]);
    moveDown(position[requestId]);
}

bool RequestQueue::isEmpty() const {
    return size == 0;
}

int RequestQueue::getSize() const {
    return size;
}
