#ifndef DISPLAY_H
#define DISPLAY_H

#include <iostream>
#include <string>
#include "File_I/RobotData_I.h"
#include "File_I/requestsData_I.h"
#include "ENVIRONMENT/Environment.h"
using namespace std;

class Display {
private:
    Environment& env;
    RobotData& robots;
    RequestData& requests;

    void showRequestGroup(string state);

public:
    Display(Environment& environment, RobotData& robotData, RequestData& requestData);

    void showEnvironment();
    void showRobots();
    void showRequests();
};

#endif
