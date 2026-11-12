#pragma once
#include"LocationData_I.h"
#include<iostream>

using namespace std;

class RequestBlock {
private:
    int id;
    int reportTime;
    int location;
    string category;
    int urgency;
    int duration;
    string state;
    int assignedRobot;

public:

    // def const
    RequestBlock() : id(), reportTime(-1), location(-1), category(""), urgency(0), duration(0), state(""), assignedRobot(-1) {}

    // param const
    RequestBlock(int id, int reportTime, int location, string category, int urgency, int duration) : id(id), reportTime(reportTime), location(location), category(category), urgency(urgency), duration(duration), state("NOT_ACTIVE"), assignedRobot(-1) {}

    // getters
    int getId() const;
    int getReportTime() const;
    int getLocation() const;
    string getCategory() const;
    int getUrgency() const;
    int getDuration() const;
    string getState() const;
    int getAssignedRobot() const;

    // Setters
    void setUrgency(int newUrgency);
    void setState(string newState);
    void setAssignedRobot(int robotId);
};

class RequestData {

    RequestBlock* arr;
    int requestCapacity;
public:

    RequestData() : arr(nullptr), requestCapacity(0) {}

    bool Load(string filePath, LocationData& LOC);

    RequestBlock*& getRequestData();

    int getRequestCount();

    ~RequestData() {
        delete[] arr;
        arr = nullptr;
    }
};
