#ifndef ROBOTMOTION_H
#define ROBOTMOTION_H

#include <string>
#include "File_I/RobotData_I.h"
#include "File_I/requestsData_I.h"
#include "File_I/parameterData_I.h"
#include "ENVIRONMENT/Environment.h"
#include "ENVIRONMENT/PathStack.h"
#include "Dispatcher.h"
#include "RequestQueue.h"
#include "StateManager.h"
#include "Logger.h"
#include "Stats.h"
using namespace std;

class RobotMotion {
private:
    RobotData& robots;
    RequestData& requests;
    Environment& env;
    Dispatcher& dispatcher;
    RequestQueue& queue;
    StateManager& state;
    Logger& logger;
    Stats& stats;

    int robotCount;
    int requestCount;
    int speed;
    int batteryPerCost;
    int batteryPerWork;
    int rechargePerStep;

    PathStack** paths;
    int* workLeft;
    int* chargerTarget;
    bool* waitingLogged;
    bool* chargerProblemLogged;

    void clearTrip(int robotId);
    void releaseToPending(int robotId, int step, string reason);
    void runOutOfBattery(int robotId, int step);

    void moveRobot(int robotId, int step);
    void arrive(int robotId, int step);
    bool handleBlockedRoad(int robotId, int step);
    bool replanChargerTrip(int robotId, int step);
    void workStep(int robotId, int step);
    void rechargeStep(int robotId, int step);

    bool needsCharging(int robotId);
    void startChargerTrip(int robotId, int step);

public:
    RobotMotion(RobotData& robotData, RequestData& requestData, Environment& environment, ParameterData& params, Dispatcher& routeDispatcher, RequestQueue& requestQueue, StateManager& stateManager, Logger& simulationLogger, Stats& simulationStats);
    ~RobotMotion();

    bool startRequestTrip(int robotId, int requestId, int step);

    void moveAndWorkAll(int step);
    void completeTasks(int step);
    void batteryAndCharging(int step);

    void takeOffline(int robotId, int step);
    void bringOnline(int robotId, int step);
    void stationWentDown(int stationId, int step);
};

#endif
