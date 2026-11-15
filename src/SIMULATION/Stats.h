#ifndef STATS_H
#define STATS_H

#include <ctime>
#include <iostream>
#include "File_I/RobotData_I.h"
#include "File_I/requestsData_I.h"
using namespace std;

class Stats {
private:
    int robotCount;
    int requestCount;

    int assignments;
    int reassignments;
    int conflicts;
    int reroutes;
    int waitingSteps;
    int rejectedActions;
    int stepsRun;

    int* robotAssignments;
    int* robotMovementCost;
    int* robotBatteryUsed;
    int* robotBusySteps;
    int* requestStartTime;
    bool* requestWaited;

    clock_t startClock;
    double runSeconds;

public:
    Stats(int robots, int requestTotal);
    ~Stats();
    Stats(const Stats&) = delete;
    Stats& operator=(const Stats&) = delete;

    void addAssignment(int robotId);
    void addReassignment();
    void addConflict(int requestId);
    void addReroute();
    void addWaitingStep();
    void addRejectedAction();

    void addMovement(int robotId, int cost, int batteryUsed);
    void addWorkBattery(int robotId, int batteryUsed);
    void addBusyStep(int robotId);
    void setRequestStart(int requestId, int step);
    void setStepsRun(int steps);

    void startTimer();
    void stopTimer();

    void printFinal(ostream& out, RobotData& robots, RequestData& requests, int maxSteps, bool showTime);
};

#endif