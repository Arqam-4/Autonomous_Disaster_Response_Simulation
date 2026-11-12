#pragma once

#include"LocationData_I.h"
#include"ConnectionData_I.h"
#include"RobotData_I.h"
#include"requestsData_I.h"

#include <iostream>

#include <fstream>

class EventBlock {
private:
    int time;
    string type;
    int value1;
    int value2;

public:

    // def const
    EventBlock() : time(-1), type(""), value1(-1), value2(-1) {}

    // param const
    EventBlock(int time, string type, int value1, int value2) : time(time), type(type), value1(value1), value2(value2) {}

    // getters
    int getTime() const;
    string getType() const;
    int getValue1() const;
    int getValue2() const;
};

class EventData {

    EventBlock* arr;
    int eventCapacity;
public:

    EventData() : arr(nullptr), eventCapacity(0) {}

    ~EventData() {
        delete[] arr;
    }

    EventData(const EventData&) = delete;
    EventData& operator=(const EventData&) = delete;

    bool Load(string filePath, LocationData& LOC, ConnectionData& CONN, RobotData& ROB, RequestData& REQ);

    EventBlock*& getEventData();

    int getEventCount();
};

