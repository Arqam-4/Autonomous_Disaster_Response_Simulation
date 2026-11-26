#ifndef DISPATCHER_H
#define DISPATCHER_H

#include <string>
#include "File_I/RobotData_I.h"
#include "File_I/requestsData_I.h"
#include "File_I/parameterData_I.h"
#include "ENVIRONMENT/Environment.h"
#include "ENVIRONMENT/PathFinder.h"
using namespace std;

class Dispatcher {
private:
    RobotData& robots;
    RequestData& requests;
    Environment& env;
    int robotCount;
    int batteryPerCost;
    int batteryPerWork;
    PathFinder** robotFinders;
    PathFinder* chargerFinder;

public:
    Dispatcher(RobotData& robotData, RequestData& requestData, Environment& environment, ParameterData& params);
    ~Dispatcher();

    bool canServe(int robotId, string category) const;
    PathFinder& getFinder(int robotId);

    void prepareRoutes();
    void refreshRobotRoutes(int robotId);
    void refreshChargerDistances();

    bool hasEnoughBattery(int battery, int routeCost, int duration, int requestLocation) const;
    int chooseRobot(int requestId);
};

#endif
