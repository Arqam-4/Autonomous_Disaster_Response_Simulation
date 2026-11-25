#include "StateManager.h"

StateManager::StateManager(RobotData& robotData, RequestData& requestData, Logger& simulationLogger, Stats& simulationStats) : robots(robotData), requests(requestData), logger(simulationLogger), stats(simulationStats) {
    robotCount = robots.getRobotCount();
    requestCount = requests.getRequestCount();
}

// Allowed robot changes. AVAILABLE -> RECHARGING is added to the report's table
// because step 6 of the report lets a free robot standing at a charger start charging.
bool StateManager::isRobotChangeAllowed(string from, string to) const {
    if (to == "UNAVAILABLE") {
        return from != "UNAVAILABLE";
    }
    if (from == "UNAVAILABLE") {
        return to == "AVAILABLE";
    }
    if (from == "AVAILABLE") {
        return to == "TRAVELLING" || to == "RECHARGING";
    }
    if (from == "TRAVELLING") {
        return to == "PERFORMING" || to == "RECHARGING" || to == "AVAILABLE";
    }
    if (from == "PERFORMING") {
        return to == "AVAILABLE";
    }
    if (from == "RECHARGING") {
        return to == "AVAILABLE";
    }
    return false;
}

bool StateManager::isRequestChangeAllowed(string from, string to) const {
    if (from == "NOT_ACTIVE") {
        return to == "PENDING";
    }
    if (from == "PENDING") {
        return to == "ASSIGNED" || to == "FAILED";
    }
    if (from == "ASSIGNED") {
        return to == "IN_PROGRESS" || to == "PENDING" || to == "FAILED";
    }
    if (from == "IN_PROGRESS") {
        return to == "COMPLETED" || to == "PENDING" || to == "FAILED";
    }
    return false;
}

void StateManager::reject(int step, int id, string text) {
    stats.addRejectedAction();
    logger.log(step, "REJECT", id, text);
}

bool StateManager::changeRobotState(int robotId, string newState, int step) {
    if (robotId < 1 || robotId > robotCount) {
        reject(step, robotId, "robot does not exist");
        return false;
    }

    RobotBlock* robotArray = robots.getRobotData();
    string oldState = robotArray[robotId].getState();

    if (!isRobotChangeAllowed(oldState, newState)) {
        reject(step, robotId, "robot state change not allowed: " + oldState + " -> " + newState);
        return false;
    }

    robotArray[robotId].setState(newState);
    logger.log(step, "ROBOT", robotId, oldState + " -> " + newState);
    return true;
}

bool StateManager::changeRequestState(int requestId, string newState, int step) {
    if (requestId < 1 || requestId > requestCount) {
        reject(step, requestId, "request does not exist");
        return false;
    }

    RequestBlock* requestArray = requests.getRequestData();
    string oldState = requestArray[requestId].getState();

    if (!isRequestChangeAllowed(oldState, newState)) {
        reject(step, requestId, "request state change not allowed: " + oldState + " -> " + newState);
        return false;
    }

    requestArray[requestId].setState(newState);
    logger.log(step, "REQUEST", requestId, oldState + " -> " + newState);
    return true;
}

// The only place where a robot and a request are linked.
// A request can have one robot only, and a robot can hold one request only.
bool StateManager::assign(int robotId, int requestId, int step) {
    if (robotId < 1 || robotId > robotCount || requestId < 1 || requestId > requestCount) {
        reject(step, requestId, "assignment with a robot or request that does not exist");
        return false;
    }

    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    if (robotArray[robotId].getState() != "AVAILABLE" || robotArray[robotId].getAssignedRequest() != -1) {
        reject(step, requestId, "assignment refused: robot " + to_string(robotId) + " is not free");
        return false;
    }

    if (requestArray[requestId].getState() != "PENDING" || requestArray[requestId].getAssignedRobot() != -1) {
        reject(step, requestId, "assignment refused: request is not pending or already has a robot");
        return false;
    }

    string capability = robotArray[robotId].getCapability();
    if (capability != requestArray[requestId].getCategory() && capability != "GENERAL") {
        reject(step, requestId, "assignment refused: robot " + to_string(robotId) + " has the wrong capability");
        return false;
    }

    changeRequestState(requestId, "ASSIGNED", step);
    requestArray[requestId].setAssignedRobot(robotId);
    robotArray[robotId].setAssignedRequest(requestId);
    changeRobotState(robotId, "TRAVELLING", step);
    return true;
}

// Completes the request only if this robot really holds it and is working on it.
bool StateManager::completeRequest(int robotId, int requestId, int step) {
    if (robotId < 1 || robotId > robotCount || requestId < 1 || requestId > requestCount) {
        reject(step, requestId, "completion with a robot or request that does not exist");
        return false;
    }

    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    if (robotArray[robotId].getAssignedRequest() != requestId || requestArray[requestId].getAssignedRobot() != robotId) {
        reject(step, requestId, "completion refused: robot " + to_string(robotId) + " does not hold this request");
        return false;
    }

    if (requestArray[requestId].getState() != "IN_PROGRESS") {
        reject(step, requestId, "completion refused: request is not in progress");
        return false;
    }

    changeRequestState(requestId, "COMPLETED", step);
    robotArray[robotId].setAssignedRequest(-1);
    changeRobotState(robotId, "AVAILABLE", step);
    return true;
}

// Takes the request away from the robot and makes it PENDING again.
// Returns the request id so the caller can put it back into the queue (-1 if the robot had none).
int StateManager::releaseRequest(int robotId, int step, string reason) {
    if (robotId < 1 || robotId > robotCount) {
        return -1;
    }

    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    int requestId = robotArray[robotId].getAssignedRequest();
    if (requestId == -1) {
        return -1;
    }

    robotArray[robotId].setAssignedRequest(-1);

    string state = requestArray[requestId].getState();
    if (requestArray[requestId].getAssignedRobot() != robotId || (state != "ASSIGNED" && state != "IN_PROGRESS")) {
        reject(step, requestId, "release refused: request is not held by robot " + to_string(robotId));
        return -1;
    }

    changeRequestState(requestId, "PENDING", step);
    requestArray[requestId].setAssignedRobot(-1);
    logger.log(step, "REQUEST", requestId, "back to the waiting list: " + reason);
    return requestId;
}

bool StateManager::failRequest(int requestId, int step, string reason) {
    if (requestId < 1 || requestId > requestCount) {
        reject(step, requestId, "request does not exist");
        return false;
    }

    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    if (!changeRequestState(requestId, "FAILED", step)) {
        return false;
    }

    int robotId = requestArray[requestId].getAssignedRobot();
    if (robotId >= 1 && robotId <= robotCount && robotArray[robotId].getAssignedRequest() == requestId) {
        robotArray[robotId].setAssignedRequest(-1);
    }

    logger.log(step, "FAIL", requestId, reason);
    return true;
}
