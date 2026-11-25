#ifndef SIMULATION_H
#define SIMULATION_H

#include <iostream>
#include <string>
#include "File_I/InputData.h"
#include "ENVIRONMENT/Environment.h"
#include "Logger.h"
#include "Stats.h"
#include "StateManager.h"
#include "RequestQueue.h"
#include "Dispatcher.h"
#include "RobotMotion.h"
#include "Display.h"
using namespace std;

class Simulation {
private:
    InputData& data;
    Environment env;
    Logger logger;
    Stats stats;
    StateManager state;
    RequestQueue queue;
    Dispatcher dispatcher;
    RobotMotion motion;
    Display display;

    int robotCount;
    int requestCount;
    int maxSteps;
    int currentStep;
    int eventPointer;
    int* futureRequests;
    int futurePointer;
    int* skippedRequests;
    bool finished;

    void sortFutureRequests();
    void fireEvents();
    void applyEvent(EventBlock& event);
    void applySetUrgency(int requestId, int newUrgency);
    void activateRequests();
    void assignPendingRequests();
    int countAvailableRobots();
    void markWaitingRequests();
    bool allWorkDone();
    void finishSimulation(string reason);

public:
    Simulation(InputData& inputData, string logPath);
    ~Simulation();

    bool step();
    void run();

    bool isFinished() const;
    int getCurrentStep() const;
    void setShowOnScreen(bool show);

    void showEnvironment();
    void showRobots();
    void showRequests();
    void showFinalStats();
};

#endif
