#include "Stats.h"
#include <iomanip>

Stats::Stats(int robots, int requestTotal) {
    robotCount = robots;
    requestCount = requestTotal;

    assignments = 0;
    reassignments = 0;
    conflicts = 0;
    reroutes = 0;
    waitingSteps = 0;
    rejectedActions = 0;
    stepsRun = 0;
    runSeconds = 0;
    startClock = clock();

    robotAssignments = new int[robotCount + 1];
    robotMovementCost = new int[robotCount + 1];
    robotBatteryUsed = new int[robotCount + 1];
    robotBusySteps = new int[robotCount + 1];
    requestStartTime = new int[requestCount + 1];
    requestWaited = new bool[requestCount + 1];

    for (int i = 0; i <= robotCount; i++) {
        robotAssignments[i] = 0;
        robotMovementCost[i] = 0;
        robotBatteryUsed[i] = 0;
        robotBusySteps[i] = 0;
    }

    for (int i = 0; i <= requestCount; i++) {
        requestStartTime[i] = -1;
        requestWaited[i] = false;
    }
}

Stats::~Stats() {
    delete[] robotAssignments;
    delete[] robotMovementCost;
    delete[] robotBatteryUsed;
    delete[] robotBusySteps;
    delete[] requestStartTime;
    delete[] requestWaited;
}

void Stats::addAssignment(int robotId) {
    assignments++;
    if (robotId >= 1 && robotId <= robotCount) {
        robotAssignments[robotId]++;
    }
}

void Stats::addReassignment() {
    reassignments++;
}

// A request that has to wait for a robot is one conflict (counted once per request).
void Stats::addConflict(int requestId) {
    if (requestId < 1 || requestId > requestCount || requestWaited[requestId]) {
        return;
    }

    requestWaited[requestId] = true;
    conflicts++;
}

void Stats::addReroute() {
    reroutes++;
}

void Stats::addWaitingStep() {
    waitingSteps++;
}

void Stats::addRejectedAction() {
    rejectedActions++;
}

void Stats::addMovement(int robotId, int cost, int batteryUsed) {
    if (robotId >= 1 && robotId <= robotCount) {
        robotMovementCost[robotId] += cost;
        robotBatteryUsed[robotId] += batteryUsed;
    }
}

void Stats::addWorkBattery(int robotId, int batteryUsed) {
    if (robotId >= 1 && robotId <= robotCount) {
        robotBatteryUsed[robotId] += batteryUsed;
    }
}

void Stats::addBusyStep(int robotId) {
    if (robotId >= 1 && robotId <= robotCount) {
        robotBusySteps[robotId]++;
    }
}

void Stats::setRequestStart(int requestId, int step) {
    if (requestId >= 1 && requestId <= requestCount) {
        requestStartTime[requestId] = step;
    }
}

void Stats::setStepsRun(int steps) {
    stepsRun = steps;
}

void Stats::startTimer() {
    startClock = clock();
}

void Stats::stopTimer() {
    runSeconds = (double)(clock() - startClock) / CLOCKS_PER_SEC;
}

// Response time = steps from the report time until the robot starts working on the request.
// The execution time is not written into the log file so that two runs give the same file.
void Stats::printFinal(ostream& out, RobotData& robots, RequestData& requests, int maxSteps, bool showTime) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    int completed = 0;
    int failed = 0;
    int pending = 0;
    int assigned = 0;
    int inProgress = 0;
    int notReported = 0;

    int responseCount = 0;
    int responseTotal = 0;
    int responseMax = 0;

    for (int id = 1; id <= requestCount; id++) {
        string state = requestArray[id].getState();

        if (state == "COMPLETED") {
            completed++;
        } else if (state == "FAILED") {
            failed++;
        } else if (state == "PENDING") {
            pending++;
        } else if (state == "ASSIGNED") {
            assigned++;
        } else if (state == "IN_PROGRESS") {
            inProgress++;
        } else {
            notReported++;
        }

        if (requestStartTime[id] >= 0) {
            int responseTime = requestStartTime[id] - requestArray[id].getReportTime();
            responseCount++;
            responseTotal += responseTime;
            if (responseTime > responseMax) {
                responseMax = responseTime;
            }
        }
    }

    int totalMovement = 0;
    int totalBattery = 0;
    for (int id = 1; id <= robotCount; id++) {
        totalMovement += robotMovementCost[id];
        totalBattery += robotBatteryUsed[id];
    }

    out << fixed << setprecision(2);
    out << "# ===== FINAL STATISTICS =====" << endl;
    out << "# Steps run: " << stepsRun << " (limit " << maxSteps << ")" << endl;
    out << "# Requests in total: " << requestCount << endl;
    out << "#   completed: " << completed << endl;
    out << "#   failed: " << failed << endl;
    out << "#   still pending: " << pending << endl;
    out << "#   still assigned: " << assigned << endl;
    out << "#   still in progress: " << inProgress << endl;
    out << "#   never reported (report time after the end): " << notReported << endl;

    if (responseCount > 0) {
        out << "# Average response time: " << (double)responseTotal / responseCount << " steps" << endl;
        out << "# Maximum response time: " << responseMax << " steps" << endl;
    } else {
        out << "# Average response time: no request was started" << endl;
        out << "# Maximum response time: no request was started" << endl;
    }

    out << "# Total movement cost: " << totalMovement << endl;
    out << "# Total battery used (travel and work): " << totalBattery << endl;
    out << "# Assignments: " << assignments << endl;
    out << "# Reassignments (request returned to pending): " << reassignments << endl;
    out << "# Conflicts (requests that had to wait for a robot): " << conflicts << endl;
    out << "# Reroutes: " << reroutes << endl;
    out << "# Waiting steps (no route available): " << waitingSteps << endl;
    out << "# Rejected actions: " << rejectedActions << endl;

    out << "# Per robot: id, capability, assignments, movement cost, battery used, busy steps, utilization, final battery, final state" << endl;
    for (int id = 1; id <= robotCount; id++) {
        double utilization = 0;
        if (stepsRun > 0) {
            utilization = 100.0 * robotBusySteps[id] / stepsRun;
        }

        out << "#   robot " << id << ": " << robotArray[id].getCapability()
            << ", " << robotAssignments[id]
            << ", " << robotMovementCost[id]
            << ", " << robotBatteryUsed[id]
            << ", " << robotBusySteps[id]
            << ", " << utilization << "%"
            << ", " << robotArray[id].getCurrentBattery() << "/" << robotArray[id].getMaxBattery()
            << ", " << robotArray[id].getState() << endl;
    }

    if (showTime) {
        out << "# Execution time: " << runSeconds << " seconds" << endl;
    }
}
