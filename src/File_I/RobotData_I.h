#pragma once
#include"LocationData_I.h"
//for PathStack, each time the robo will have to go to a loc it will use the stack and then it will clean the stack
#include"../DS/PathStack.h"
#include <iostream>

using namespace std;

class RobotBlock {
private:
    int id;
    int startLocation;
    int currentLocation;
    string capability;
    string state;
    int currentBattery;
    int maxBattery;
    int initialBattery;
    int assignedRequest;
    PathStack pathStack;

public:

    // def const
    RobotBlock() : id(0), startLocation(-1), currentLocation(-1), capability(""), state(""), currentBattery(0), maxBattery(0), initialBattery(0), assignedRequest(-1) {}

    // param const
    RobotBlock(int id, int startLocation, string capability, int maxBattery, int initialBattery, int maxLoc) : id(id), startLocation(startLocation), currentLocation(startLocation), capability(capability), state("AVAILABLE"), currentBattery(initialBattery), maxBattery(maxBattery), initialBattery(initialBattery), assignedRequest(-1), pathStack(maxLoc) {}

    // getters
    int getId() const;
    int getStartLocation() const;
    int getCurrentLocation() const;
    string getCapability() const;
    string getState() const;
    int getCurrentBattery() const;
    int getMaxBattery() const;
    int getInitialBattery() const;
    int getAssignedRequest() const;

    // Setters
    void setCurrentLocation(int location);
    void setState(string newState);
    void setAssignedRequest(int requestId);
    void setCurrentBattery(int battery);
};

class RobotData {
    
    RobotBlock* arr;
    int robotCapacity;
public:

    RobotData(): arr(nullptr), robotCapacity(0) {}

    bool Load(string filePath, LocationData& LOC);

    RobotBlock*& getRobotData();
    
    int getRobotCount();

    ~RobotData() {
        delete[] arr;
        arr = nullptr;
    }
};