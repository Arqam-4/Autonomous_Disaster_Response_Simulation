#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include "File_I/requestsData_I.h"

class RequestQueue {
private:
    RequestData& requests;
    int* heap;
    int* position;
    int size;
    int capacity;

    bool isBefore(int firstId, int secondId) const;
    void swapItems(int firstIndex, int secondIndex);
    void moveUp(int index);
    void moveDown(int index);

public:
    RequestQueue(RequestData& requestData);
    ~RequestQueue();

    bool insert(int requestId);
    int extractTop();
    bool contains(int requestId) const;
    void updateUrgency(int requestId);

    bool isEmpty() const;
    int getSize() const;
};

#endif
