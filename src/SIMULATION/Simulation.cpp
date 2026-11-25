#include "Simulation.h"

Simulation::Simulation(InputData& inputData, string logPath) :
    data(inputData),
    env(inputData.getLOC(), inputData.getCONNECTIONS()),
    stats(inputData.getROBOTS().getRobotCount(), inputData.getREQUESTS().getRequestCount()),
    state(inputData.getROBOTS(), inputData.getREQUESTS(), logger, stats),
    queue(inputData.getREQUESTS()),
    dispatcher(inputData.getROBOTS(), inputData.getREQUESTS(), env, inputData.getPARAM()),
    motion(inputData.getROBOTS(), inputData.getREQUESTS(), env, inputData.getPARAM(), dispatcher, queue, state, logger, stats),
    display(env, inputData.getROBOTS(), inputData.getREQUESTS()) {

    robotCount = data.getROBOTS().getRobotCount();
    requestCount = data.getREQUESTS().getRequestCount();
    maxSteps = data.getPARAM().getMaxSteps();
    currentStep = 0;
    eventPointer = 0;
    futurePointer = 0;
    finished = false;

    futureRequests = new int[requestCount + 1];
    skippedRequests = new int[requestCount + 1];
    sortFutureRequests();

    if (!logger.open(logPath)) {
        cout << "Warning: the log file " << logPath << " could not be opened. The simulation will run without a log file." << endl;
    }

    logger.log(0, "SYSTEM", 0, "simulation started: " + to_string(env.getLocationCount()) + " locations; " + to_string(robotCount)
        + " robots; " + to_string(requestCount) + " requests; step limit " + to_string(maxSteps));
    stats.startTimer();
}

Simulation::~Simulation() {
    delete[] futureRequests;
    delete[] skippedRequests;
}

// Request ids sorted by report time (insertion sort, equal times keep the smaller id first).
void Simulation::sortFutureRequests() {
    RequestBlock* requestArray = data.getREQUESTS().getRequestData();

    for (int i = 0; i < requestCount; i++) {
        futureRequests[i] = i + 1;
    }

    for (int i = 1; i < requestCount; i++) {
        int current = futureRequests[i];
        int j = i - 1;

        while (j >= 0 && requestArray[futureRequests[j]].getReportTime() > requestArray[current].getReportTime()) {
            futureRequests[j + 1] = futureRequests[j];
            j--;
        }

        futureRequests[j + 1] = current;
    }
}

// One time step, in the order of the report:
// 1 events, 2 new requests, 3 move/work/charge, 4 complete work, 5 assign, 6 battery and charging.
bool Simulation::step() {
    if (finished) {
        return false;
    }

    fireEvents();
    activateRequests();
    motion.moveAndWorkAll(currentStep);
    motion.completeTasks(currentStep);
    assignPendingRequests();
    markWaitingRequests();
    motion.batteryAndCharging(currentStep);

    currentStep++;
    stats.setStepsRun(currentStep);

    if (currentStep >= maxSteps) {
        finishSimulation("step limit reached");
    } else if (allWorkDone()) {
        finishSimulation("all requests are finished");
    }

    return true;
}

void Simulation::run() {
    while (!finished) {
        step();
    }
}

// Events with the same time keep the order of the file.
void Simulation::fireEvents() {
    EventBlock* eventArray = data.getEVENTS().getEventData();
    int eventCount = data.getEVENTS().getEventCount();

    while (eventPointer < eventCount && eventArray[eventPointer].getTime() <= currentStep) {
        applyEvent(eventArray[eventPointer]);
        eventPointer++;
    }
}

void Simulation::applyEvent(EventBlock& event) {
    string type = event.getType();
    int value1 = event.getValue1();
    int value2 = event.getValue2();

    if (type == "BLOCK") {
        if (!env.isRoadOpen(value1)) {
            logger.log(currentStep, "EVENT", value1, "BLOCK ignored: road is already blocked");
        } else {
            env.setRoadOpen(value1, false);
            logger.log(currentStep, "EVENT", value1, "road blocked");
        }
    } else if (type == "UNBLOCK") {
        if (env.isRoadOpen(value1)) {
            logger.log(currentStep, "EVENT", value1, "UNBLOCK ignored: road is already open");
        } else {
            env.setRoadOpen(value1, true);
            logger.log(currentStep, "EVENT", value1, "road opened again");
        }
    } else if (type == "STATION_DOWN") {
        if (!env.isChargingStation(value1)) {
            stats.addRejectedAction();
            logger.log(currentStep, "REJECT", value1, "STATION_DOWN ignored: location is not a charging station");
        } else if (!env.isStationWorking(value1)) {
            logger.log(currentStep, "EVENT", value1, "STATION_DOWN ignored: station is already down");
        } else {
            env.setStationDown(value1, true);
            logger.log(currentStep, "EVENT", value1, "charging station is down");
            motion.stationWentDown(value1, currentStep);
        }
    } else if (type == "STATION_UP") {
        if (!env.isChargingStation(value1)) {
            stats.addRejectedAction();
            logger.log(currentStep, "REJECT", value1, "STATION_UP ignored: location is not a charging station");
        } else if (env.isStationWorking(value1)) {
            logger.log(currentStep, "EVENT", value1, "STATION_UP ignored: station is already working");
        } else {
            env.setStationDown(value1, false);
            logger.log(currentStep, "EVENT", value1, "charging station works again");
        }
    } else if (type == "SET_URGENCY") {
        applySetUrgency(value1, value2);
    } else if (type == "ROBOT_OFFLINE") {
        logger.log(currentStep, "EVENT", value1, "robot goes offline");
        motion.takeOffline(value1, currentStep);
    } else if (type == "ROBOT_ONLINE") {
        logger.log(currentStep, "EVENT", value1, "robot comes back online");
        motion.bringOnline(value1, currentStep);
    } else {
        stats.addRejectedAction();
        logger.log(currentStep, "REJECT", 0, "unknown event type " + type);
    }
}

// The new urgency is stored for every request that is not finished.
// A waiting request is moved to its new place in the queue; one that has a robot is not interrupted.
void Simulation::applySetUrgency(int requestId, int newUrgency) {
    RequestBlock* requestArray = data.getREQUESTS().getRequestData();
    string requestState = requestArray[requestId].getState();

    if (requestState == "COMPLETED" || requestState == "FAILED") {
        logger.log(currentStep, "EVENT", requestId, "SET_URGENCY ignored: request is already " + requestState);
        return;
    }

    int oldUrgency = requestArray[requestId].getUrgency();
    requestArray[requestId].setUrgency(newUrgency);

    if (requestState == "PENDING") {
        queue.updateUrgency(requestId);
    }

    logger.log(currentStep, "EVENT", requestId, "urgency " + to_string(oldUrgency) + " -> " + to_string(newUrgency) + " (request is " + requestState + ")");
}

// Requests whose report time has come become PENDING and enter the queue.
void Simulation::activateRequests() {
    RequestBlock* requestArray = data.getREQUESTS().getRequestData();

    while (futurePointer < requestCount) {
        int requestId = futureRequests[futurePointer];

        if (requestArray[requestId].getReportTime() > currentStep) {
            break;
        }

        futurePointer++;

        if (requestArray[requestId].getState() != "NOT_ACTIVE") {
            continue;
        }

        state.changeRequestState(requestId, "PENDING", currentStep);
        queue.insert(requestId);
        logger.log(currentStep, "REQUEST", requestId, "reported: " + requestArray[requestId].getCategory() + " at location "
            + to_string(requestArray[requestId].getLocation()) + "; urgency " + to_string(requestArray[requestId].getUrgency())
            + "; work steps " + to_string(requestArray[requestId].getDuration()));
    }
}

int Simulation::countAvailableRobots() {
    RobotBlock* robotArray = data.getROBOTS().getRobotData();
    int count = 0;

    for (int id = 1; id <= robotCount; id++) {
        if (robotArray[id].getState() == "AVAILABLE") {
            count++;
        }
    }

    return count;
}

// After the assignment round, every request that is still PENDING had to wait for a robot.
void Simulation::markWaitingRequests() {
    RequestBlock* requestArray = data.getREQUESTS().getRequestData();

    for (int id = 1; id <= requestCount; id++) {
        if (requestArray[id].getState() == "PENDING") {
            stats.addConflict(id);
        }
    }
}

// Goes through the waiting requests from the most important one down.
// A request nobody can take is set aside, and all set-aside requests go back to the queue at the end.
void Simulation::assignPendingRequests() {
    if (queue.isEmpty()) {
        return;
    }

    int availableRobots = countAvailableRobots();
    if (availableRobots == 0) {
        return;
    }

    dispatcher.prepareRoutes();
    int skippedCount = 0;

    while (!queue.isEmpty() && availableRobots > 0) {
        int requestId = queue.extractTop();
        int robotId = dispatcher.chooseRobot(requestId);

        if (robotId == -1) {
            skippedRequests[skippedCount] = requestId;
            skippedCount++;
            continue;
        }

        if (motion.startRequestTrip(robotId, requestId, currentStep)) {
            stats.addAssignment(robotId);
            availableRobots--;
        } else {
            skippedRequests[skippedCount] = requestId;
            skippedCount++;
        }
    }

    for (int i = 0; i < skippedCount; i++) {
        queue.insert(skippedRequests[i]);
    }
}

// The simulation can stop early when every request is finished and no robot is on the road or working.
bool Simulation::allWorkDone() {
    RobotBlock* robotArray = data.getROBOTS().getRobotData();
    RequestBlock* requestArray = data.getREQUESTS().getRequestData();

    for (int id = 1; id <= requestCount; id++) {
        string requestState = requestArray[id].getState();
        if (requestState != "COMPLETED" && requestState != "FAILED") {
            return false;
        }
    }

    for (int id = 1; id <= robotCount; id++) {
        string robotState = robotArray[id].getState();
        if (robotState == "TRAVELLING" || robotState == "PERFORMING") {
            return false;
        }
    }

    return true;
}

// Requests that are still open at the end become FAILED. Requests that were never reported stay NOT_ACTIVE.
void Simulation::finishSimulation(string reason) {
    RobotBlock* robotArray = data.getROBOTS().getRobotData();
    RequestBlock* requestArray = data.getREQUESTS().getRequestData();

    for (int id = 1; id <= requestCount; id++) {
        string requestState = requestArray[id].getState();

        if (requestState != "PENDING" && requestState != "ASSIGNED" && requestState != "IN_PROGRESS") {
            continue;
        }

        int robotId = requestArray[id].getAssignedRobot();
        if (robotId >= 1 && robotId <= robotCount && robotArray[robotId].getAssignedRequest() == id) {
            state.changeRobotState(robotId, "AVAILABLE", currentStep);
        }

        state.failRequest(id, currentStep, "simulation ended before the request was completed");
    }

    finished = true;
    stats.stopTimer();
    logger.log(currentStep, "SYSTEM", 0, "simulation finished: " + reason);

    if (logger.isOpen()) {
        stats.printFinal(logger.getFile(), data.getROBOTS(), data.getREQUESTS(), maxSteps, false);
        logger.close();
    }
}

bool Simulation::isFinished() const {
    return finished;
}

int Simulation::getCurrentStep() const {
    return currentStep;
}

void Simulation::setShowOnScreen(bool show) {
    logger.setShowOnScreen(show);
}

void Simulation::showEnvironment() {
    display.showEnvironment();
}

void Simulation::showRobots() {
    display.showRobots();
}

void Simulation::showRequests() {
    display.showRequests();
}

void Simulation::showFinalStats() {
    stats.printFinal(cout, data.getROBOTS(), data.getREQUESTS(), maxSteps, true);
}
