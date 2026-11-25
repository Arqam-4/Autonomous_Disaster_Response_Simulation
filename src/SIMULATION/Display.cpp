#include "Display.h"

Display::Display(Environment& environment, RobotData& robotData, RequestData& requestData) : env(environment), robots(robotData), requests(requestData) {
}

void Display::showEnvironment() {
    int roadCount = env.getRoadCount();
    int blockedCount = 0;

    for (int id = 1; id <= roadCount; id++) {
        if (!env.isRoadOpen(id)) {
            blockedCount++;
        }
    }

    cout << endl;
    cout << "===== Environment =====" << endl;
    cout << "Locations: " << env.getLocationCount() << endl;
    cout << "Roads: " << roadCount << " (" << roadCount - blockedCount << " open, " << blockedCount << " blocked)" << endl;

    cout << "Blocked roads:";
    if (blockedCount == 0) {
        cout << " none";
    }
    for (int id = 1; id <= roadCount; id++) {
        if (!env.isRoadOpen(id)) {
            cout << " " << id;
        }
    }
    cout << endl;

    cout << "Charging stations:" << endl;
    for (int id = 1; id <= env.getLocationCount(); id++) {
        if (env.isChargingStation(id)) {
            cout << "  " << id << " " << env.getLocationName(id);
            if (env.isStationWorking(id)) {
                cout << " - working" << endl;
            } else {
                cout << " - DOWN" << endl;
            }
        }
    }
}

void Display::showRobots() {
    RobotBlock* robotArray = robots.getRobotData();

    cout << endl;
    cout << "===== Robots =====" << endl;

    for (int id = 1; id <= robots.getRobotCount(); id++) {
        int location = robotArray[id].getCurrentLocation();

        cout << "Robot " << id << " (" << robotArray[id].getCapability() << "): "
             << robotArray[id].getState()
             << ", at " << location << " " << env.getLocationName(location)
             << ", battery " << robotArray[id].getCurrentBattery() << "/" << robotArray[id].getMaxBattery();

        if (robotArray[id].getAssignedRequest() != -1) {
            cout << ", request " << robotArray[id].getAssignedRequest();
        }
        cout << endl;
    }
}

void Display::showRequestGroup(string state) {
    RequestBlock* requestArray = requests.getRequestData();
    int requestCount = requests.getRequestCount();

    int groupSize = 0;
    for (int id = 1; id <= requestCount; id++) {
        if (requestArray[id].getState() == state) {
            groupSize++;
        }
    }

    cout << state << " (" << groupSize << ")" << endl;

    for (int id = 1; id <= requestCount; id++) {
        if (requestArray[id].getState() != state) {
            continue;
        }

        cout << "  Request " << id << ": " << requestArray[id].getCategory()
             << ", urgency " << requestArray[id].getUrgency()
             << ", at " << requestArray[id].getLocation()
             << ", reported at step " << requestArray[id].getReportTime()
             << ", duration " << requestArray[id].getDuration();

        if (requestArray[id].getAssignedRobot() != -1) {
            cout << ", robot " << requestArray[id].getAssignedRobot();
        }
        cout << endl;
    }
}

void Display::showRequests() {
    cout << endl;
    cout << "===== Requests =====" << endl;
    showRequestGroup("PENDING");
    showRequestGroup("ASSIGNED");
    showRequestGroup("IN_PROGRESS");
    showRequestGroup("COMPLETED");
    showRequestGroup("FAILED");
    showRequestGroup("NOT_ACTIVE");
}
