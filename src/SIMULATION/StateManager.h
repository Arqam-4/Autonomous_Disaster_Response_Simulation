#ifndef STATEMANAGER_H
#define STATEMANAGER_H

#include <string>
#include "File_I/RobotData_I.h"
#include "File_I/requestsData_I.h"
#include "Logger.h"
#include "Stats.h"
using namespace std;

class StateManager {
private:
    RobotData& robots;
    RequestData& requests;
    Logger& logger;
    Stats& stats;
    int robotCount;
    int requestCount;

    bool isRobotChangeAllowed(string from, string to) const;
    bool isRequestChangeAllowed(string from, string to) const;
    void reject(int step, int id, string text);

public:
    StateManager(RobotData& robotData, RequestData& requestData, Logger& simulationLogger, Stats& simulationStats);

    bool changeRobotState(int robotId, string newState, int step);
    bool changeRequestState(int requestId, string newState, int step);

    bool assign(int robotId, int requestId, int step);
    bool completeRequest(int robotId, int requestId, int step);
    int releaseRequest(int robotId, int step, string reason);
    bool failRequest(int requestId, int step, string reason);
};

#endif
