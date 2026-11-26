#include "RobotMotion.h"

RobotMotion::RobotMotion(RobotData& robotData, RequestData& requestData, Environment& environment, ParameterData& params, Dispatcher& routeDispatcher, RequestQueue& requestQueue, StateManager& stateManager, Logger& simulationLogger, Stats& simulationStats) : robots(robotData), requests(requestData), env(environment), dispatcher(routeDispatcher), queue(requestQueue), state(stateManager), logger(simulationLogger), stats(simulationStats) {
    robotCount = robots.getRobotCount();
    requestCount = requests.getRequestCount();
    speed = params.getSpeed();
    batteryPerCost = params.getBatteryPerCostUnit();
    batteryPerWork = params.getBatteryPerWorkStep();
    rechargePerStep = params.getRechargePerStep();

    paths = new PathStack*[robotCount + 1];
    workLeft = new int[robotCount + 1];
    chargerTarget = new int[robotCount + 1];
    waitingLogged = new bool[robotCount + 1];
    chargerProblemLogged = new bool[robotCount + 1];

    for (int i = 0; i <= robotCount; i++) {
        paths[i] = new PathStack(env.getLocationCount() + 1);
        workLeft[i] = 0;
        chargerTarget[i] = -1;
        waitingLogged[i] = false;
        chargerProblemLogged[i] = false;
    }
}

RobotMotion::~RobotMotion() {
    for (int i = 0; i <= robotCount; i++) {
        delete paths[i];
    }

    delete[] paths;
    delete[] workLeft;
    delete[] chargerTarget;
    delete[] waitingLogged;
    delete[] chargerProblemLogged;
}

void RobotMotion::clearTrip(int robotId) {
    paths[robotId]->stackClean();
    workLeft[robotId] = 0;
    chargerTarget[robotId] = -1;
    waitingLogged[robotId] = false;
}

// The request goes back to the waiting list and the robot forgets its trip.
void RobotMotion::releaseToPending(int robotId, int step, string reason) {
    int requestId = state.releaseRequest(robotId, step, reason);
    clearTrip(robotId);

    if (requestId != -1) {
        queue.insert(requestId);
        stats.addReassignment();
    }
}

void RobotMotion::runOutOfBattery(int robotId, int step) {
    logger.log(step, "FAIL", robotId, "robot has no battery left to continue");
    releaseToPending(robotId, step, "robot ran out of battery");
    state.changeRobotState(robotId, "UNAVAILABLE", step);
}

// Called right after the dispatcher chose a robot. Links them and loads the route.
bool RobotMotion::startRequestTrip(int robotId, int requestId, int step) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    if (!state.assign(robotId, requestId, step)) {
        return false;
    }

    int location = requestArray[requestId].getLocation();
    PathFinder& finder = dispatcher.getFinder(robotId);
    int hops = finder.buildPath(location, *paths[robotId]);

    if (hops < 0) {
        logger.log(step, "FAIL", robotId, "no route found after assignment");
        releaseToPending(robotId, step, "no route to the request");
        state.changeRobotState(robotId, "AVAILABLE", step);
        return false;
    }

    chargerTarget[robotId] = -1;
    workLeft[robotId] = 0;
    waitingLogged[robotId] = false;
    chargerProblemLogged[robotId] = false;

    logger.log(step, "ASSIGN", requestId, "robot " + to_string(robotId) + " takes request " + to_string(requestId)
        + "; route cost " + to_string(finder.getDistance(location)) + " over " + to_string(hops)
        + " roads; robot battery " + to_string(robotArray[robotId].getCurrentBattery()));
    return true;
}

// Step 3 of the step order: every travelling, working or charging robot does one step.
void RobotMotion::moveAndWorkAll(int step) {
    RobotBlock* robotArray = robots.getRobotData();

    for (int id = 1; id <= robotCount; id++) {
        string robotState = robotArray[id].getState();

        if (robotState == "TRAVELLING") {
            stats.addBusyStep(id);
            moveRobot(id, step);
        } else if (robotState == "PERFORMING") {
            stats.addBusyStep(id);
            workStep(id, step);
        } else if (robotState == "RECHARGING") {
            rechargeStep(id, step);
        }
    }
}

// A robot moves up to "speed" roads per step. Before every road it checks that the road is open.
void RobotMotion::moveRobot(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();
    PathStack& path = *paths[robotId];

    // A robot driving to a charger needs that charger to still be working.
    if (robotArray[robotId].getAssignedRequest() == -1 && chargerTarget[robotId] != -1 && !env.isStationWorking(chargerTarget[robotId])) {
        logger.log(step, "ROUTE", robotId, "charging station " + to_string(chargerTarget[robotId]) + " is down; looking for another one");
        if (!replanChargerTrip(robotId, step)) {
            return;
        }
    }

    int hopsLeft = speed;

    while (robotArray[robotId].getState() == "TRAVELLING") {
        if (path.isEmpty()) {
            arrive(robotId, step);
            break;
        }

        if (hopsLeft == 0) {
            break;
        }

        int connectionId = path.getTopConnection();

        if (!env.isRoadOpen(connectionId)) {
            if (!handleBlockedRoad(robotId, step)) {
                break;
            }
            continue;
        }

        int cost = path.getTopCost();
        int batteryNeeded = cost * batteryPerCost;
        int battery = robotArray[robotId].getCurrentBattery();

        if (battery < batteryNeeded) {
            runOutOfBattery(robotId, step);
            break;
        }

        int from = robotArray[robotId].getCurrentLocation();
        int to = path.peek();

        robotArray[robotId].setCurrentLocation(to);
        robotArray[robotId].setCurrentBattery(battery - batteryNeeded);
        path.stackDelete();
        waitingLogged[robotId] = false;
        hopsLeft--;

        stats.addMovement(robotId, cost, batteryNeeded);
        logger.log(step, "MOVE", robotId, "location " + to_string(from) + " -> " + to_string(to) + " by road " + to_string(connectionId)
            + "; cost " + to_string(cost) + "; battery " + to_string(battery - batteryNeeded));
    }
}

// The route is finished. Either the robot reached its request or its charging station.
void RobotMotion::arrive(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    int requestId = robotArray[robotId].getAssignedRequest();
    int location = robotArray[robotId].getCurrentLocation();

    if (requestId != -1) {
        if (location != requestArray[requestId].getLocation()) {
            logger.log(step, "FAIL", robotId, "robot stopped at the wrong place");
            releaseToPending(robotId, step, "robot did not reach the request location");
            state.changeRobotState(robotId, "AVAILABLE", step);
            return;
        }

        state.changeRequestState(requestId, "IN_PROGRESS", step);
        state.changeRobotState(robotId, "PERFORMING", step);
        workLeft[robotId] = requestArray[requestId].getDuration();
        stats.setRequestStart(requestId, step);
        logger.log(step, "WORK", robotId, "arrived at location " + to_string(location) + " and starts request " + to_string(requestId)
            + "; work steps " + to_string(workLeft[robotId]));
        return;
    }

    chargerTarget[robotId] = -1;

    if (env.isStationWorking(location) && rechargePerStep > 0 && robotArray[robotId].getCurrentBattery() < robotArray[robotId].getMaxBattery()) {
        state.changeRobotState(robotId, "RECHARGING", step);
        logger.log(step, "CHARGE", robotId, "arrived at charging station " + to_string(location) + " and starts charging");
    } else {
        state.changeRobotState(robotId, "AVAILABLE", step);
        logger.log(step, "CHARGE", robotId, "arrived at location " + to_string(location) + " but cannot charge there");
    }
}

// A road on the way is blocked. Returns true if a new route was loaded and the robot can go on.
bool RobotMotion::handleBlockedRoad(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    int requestId = robotArray[robotId].getAssignedRequest();

    if (requestId == -1) {
        return replanChargerTrip(robotId, step);
    }

    int blockedRoad = paths[robotId]->getTopConnection();
    int target = requestArray[requestId].getLocation();
    PathFinder& finder = dispatcher.getFinder(robotId);
    finder.runFrom(robotArray[robotId].getCurrentLocation());

    if (!finder.canReach(target)) {
        stats.addWaitingStep();
        if (!waitingLogged[robotId]) {
            logger.log(step, "ROUTE", robotId, "road " + to_string(blockedRoad) + " is blocked and there is no other route to request "
                + to_string(requestId) + "; robot waits");
            waitingLogged[robotId] = true;
        }
        return false;
    }

    dispatcher.refreshChargerDistances();
    int newCost = finder.getDistance(target);

    if (!dispatcher.hasEnoughBattery(robotArray[robotId].getCurrentBattery(), newCost, requestArray[requestId].getDuration(), target)) {
        logger.log(step, "FAIL", robotId, "new route to request " + to_string(requestId) + " needs more battery than the robot has");
        releaseToPending(robotId, step, "new route needs more battery");
        state.changeRobotState(robotId, "AVAILABLE", step);
        return false;
    }

    finder.buildPath(target, *paths[robotId]);
    waitingLogged[robotId] = false;
    stats.addReroute();
    logger.log(step, "ROUTE", robotId, "road " + to_string(blockedRoad) + " is blocked; new route cost " + to_string(newCost)
        + " over " + to_string(paths[robotId]->getSize()) + " roads");
    return true;
}

// Finds the nearest working charger again (the old one is down or the road to it is blocked).
bool RobotMotion::replanChargerTrip(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    PathFinder& finder = dispatcher.getFinder(robotId);
    finder.runFrom(robotArray[robotId].getCurrentLocation());
    int station = finder.findNearestCharger();

    if (station == -1 || finder.getDistance(station) * batteryPerCost > robotArray[robotId].getCurrentBattery()) {
        logger.log(step, "ROUTE", robotId, "no working charging station can be reached; charging trip cancelled");
        clearTrip(robotId);
        state.changeRobotState(robotId, "AVAILABLE", step);
        return false;
    }

    finder.buildPath(station, *paths[robotId]);
    chargerTarget[robotId] = station;
    stats.addReroute();
    logger.log(step, "ROUTE", robotId, "new route to charging station " + to_string(station) + "; cost " + to_string(finder.getDistance(station)));
    return true;
}

void RobotMotion::workStep(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    if (workLeft[robotId] <= 0) {
        return;
    }

    int battery = robotArray[robotId].getCurrentBattery();

    if (battery < batteryPerWork) {
        runOutOfBattery(robotId, step);
        return;
    }

    robotArray[robotId].setCurrentBattery(battery - batteryPerWork);
    workLeft[robotId]--;
    stats.addWorkBattery(robotId, batteryPerWork);

    logger.log(step, "WORK", robotId, "working on request " + to_string(robotArray[robotId].getAssignedRequest())
        + "; steps left " + to_string(workLeft[robotId]) + "; battery " + to_string(battery - batteryPerWork));
}

void RobotMotion::rechargeStep(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    int location = robotArray[robotId].getCurrentLocation();

    if (!env.isStationWorking(location)) {
        logger.log(step, "CHARGE", robotId, "charging station is not working; charging stopped");
        state.changeRobotState(robotId, "AVAILABLE", step);
        return;
    }

    int maxBattery = robotArray[robotId].getMaxBattery();
    int newBattery = robotArray[robotId].getCurrentBattery() + rechargePerStep;
    if (newBattery > maxBattery) {
        newBattery = maxBattery;
    }

    robotArray[robotId].setCurrentBattery(newBattery);
    logger.log(step, "CHARGE", robotId, "charging; battery " + to_string(newBattery) + "/" + to_string(maxBattery));

    if (newBattery >= maxBattery) {
        state.changeRobotState(robotId, "AVAILABLE", step);
    }
}

// Step 4: robots whose work is finished complete their request and become free.
void RobotMotion::completeTasks(int step) {
    RobotBlock* robotArray = robots.getRobotData();

    for (int id = 1; id <= robotCount; id++) {
        if (robotArray[id].getState() != "PERFORMING" || workLeft[id] != 0) {
            continue;
        }

        int requestId = robotArray[id].getAssignedRequest();

        if (requestId != -1 && state.completeRequest(id, requestId, step)) {
            logger.log(step, "WORK", id, "finished request " + to_string(requestId));
            clearTrip(id);
            continue;
        }

        // Should never happen, but a robot must not stay stuck in PERFORMING.
        releaseToPending(id, step, "work could not be completed");
        state.changeRobotState(id, "AVAILABLE", step);
    }
}

// Step 6: empty robots are made UNAVAILABLE, free robots at a charger start charging,
// and free robots that cannot afford the nearest waiting request drive to a charger.
void RobotMotion::batteryAndCharging(int step) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    bool anyPending = false;
    for (int id = 1; id <= requestCount; id++) {
        if (requestArray[id].getState() == "PENDING") {
            anyPending = true;
            break;
        }
    }

    if (anyPending) {
        dispatcher.refreshChargerDistances();
    }

    for (int id = 1; id <= robotCount; id++) {
        string robotState = robotArray[id].getState();
        int location = robotArray[id].getCurrentLocation();
        int battery = robotArray[id].getCurrentBattery();

        if (robotState == "UNAVAILABLE") {
            continue;
        }

        if (battery == 0 && !env.isStationWorking(location)) {
            runOutOfBattery(id, step);
            continue;
        }

        if (robotState != "AVAILABLE") {
            continue;
        }

        if (rechargePerStep <= 0 || battery >= robotArray[id].getMaxBattery()) {
            continue;
        }

        if (env.isStationWorking(location)) {
            state.changeRobotState(id, "RECHARGING", step);
            chargerProblemLogged[id] = false;
            logger.log(step, "CHARGE", id, "starts charging at station " + to_string(location) + "; battery " + to_string(battery));
            continue;
        }

        if (anyPending && needsCharging(id)) {
            startChargerTrip(id, step);
        }
    }
}

// True if the robot could reach a waiting request but does not have the battery for the nearest one.
bool RobotMotion::needsCharging(int robotId) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    dispatcher.refreshRobotRoutes(robotId);
    PathFinder& finder = dispatcher.getFinder(robotId);

    int nearestRequest = -1;
    int nearestDistance = distinf;

    for (int id = 1; id <= requestCount; id++) {
        if (requestArray[id].getState() != "PENDING") {
            continue;
        }
        if (!dispatcher.canServe(robotId, requestArray[id].getCategory())) {
            continue;
        }
        if (!finder.canReach(requestArray[id].getLocation())) {
            continue;
        }

        int distance = finder.getDistance(requestArray[id].getLocation());
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestRequest = id;
        }
    }

    if (nearestRequest == -1) {
        return false;
    }

    return !dispatcher.hasEnoughBattery(robotArray[robotId].getCurrentBattery(), nearestDistance,
        requestArray[nearestRequest].getDuration(), requestArray[nearestRequest].getLocation());
}

// The robot's route table is already fresh because needsCharging just ran it.
void RobotMotion::startChargerTrip(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    PathFinder& finder = dispatcher.getFinder(robotId);
    int station = finder.findNearestCharger();

    if (station == -1) {
        if (!chargerProblemLogged[robotId]) {
            logger.log(step, "CHARGE", robotId, "battery too low for the waiting requests but no working charging station can be reached");
            chargerProblemLogged[robotId] = true;
        }
        return;
    }

    int cost = finder.getDistance(station);

    if (cost * batteryPerCost > robotArray[robotId].getCurrentBattery()) {
        if (!chargerProblemLogged[robotId]) {
            logger.log(step, "CHARGE", robotId, "battery too low and charging station " + to_string(station) + " is too far to reach");
            chargerProblemLogged[robotId] = true;
        }
        return;
    }

    finder.buildPath(station, *paths[robotId]);
    chargerTarget[robotId] = station;
    workLeft[robotId] = 0;
    chargerProblemLogged[robotId] = false;
    state.changeRobotState(robotId, "TRAVELLING", step);
    logger.log(step, "CHARGE", robotId, "battery too low for the waiting requests; driving to charging station " + to_string(station)
        + "; cost " + to_string(cost));
}

// Event: robot goes offline. Whatever it was doing stops and its request becomes PENDING again.
void RobotMotion::takeOffline(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    if (robotArray[robotId].getState() == "UNAVAILABLE") {
        logger.log(step, "ENV", robotId, "robot is already offline; event ignored");
        return;
    }

    releaseToPending(robotId, step, "robot went offline");
    state.changeRobotState(robotId, "UNAVAILABLE", step);
}

void RobotMotion::bringOnline(int robotId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    if (robotArray[robotId].getState() != "UNAVAILABLE") {
        logger.log(step, "ENV", robotId, "robot is already online; event ignored");
        return;
    }

    clearTrip(robotId);
    state.changeRobotState(robotId, "AVAILABLE", step);
}

// Event: a charging station stopped working. Robots charging there stop at once.
void RobotMotion::stationWentDown(int stationId, int step) {
    RobotBlock* robotArray = robots.getRobotData();

    for (int id = 1; id <= robotCount; id++) {
        if (robotArray[id].getState() == "RECHARGING" && robotArray[id].getCurrentLocation() == stationId) {
            logger.log(step, "CHARGE", id, "station " + to_string(stationId) + " went down; charging stopped");
            state.changeRobotState(id, "AVAILABLE", step);
        }
    }
}
