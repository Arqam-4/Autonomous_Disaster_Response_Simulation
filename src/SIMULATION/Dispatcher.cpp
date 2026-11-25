#include "Dispatcher.h"

Dispatcher::Dispatcher(RobotData& robotData, RequestData& requestData, Environment& environment, ParameterData& params) : robots(robotData), requests(requestData), env(environment) {
    robotCount = robots.getRobotCount();
    batteryPerCost = params.getBatteryPerCostUnit();
    batteryPerWork = params.getBatteryPerWorkStep();

    robotFinders = new Pathfinder*[robotCount + 1];
    for (int i = 0; i <= robotCount; i++) {
        robotFinders[i] = new Pathfinder(env);
    }

    chargerFinder = new Pathfinder(env);
}

Dispatcher::~Dispatcher() {
    for (int i = 0; i <= robotCount; i++) {
        delete robotFinders[i];
    }

    delete[] robotFinders;
    delete chargerFinder;
}

bool Dispatcher::canServe(int robotId, string category) const {
    RobotBlock* robotArray = robots.getRobotData();
    string capability = robotArray[robotId].getCapability();
    return capability == category || capability == "GENERAL";
}

Pathfinder& Dispatcher::getFinder(int robotId) {
    return *robotFinders[robotId];
}

// One Dijkstra for every free robot, done once before a round of assignments.
void Dispatcher::prepareRoutes() {
    RobotBlock* robotArray = robots.getRobotData();

    for (int id = 1; id <= robotCount; id++) {
        if (robotArray[id].getState() == "AVAILABLE") {
            robotFinders[id]->runFrom(robotArray[id].getCurrentLocation());
        }
    }

    refreshChargerDistances();
}

void Dispatcher::refreshRobotRoutes(int robotId) {
    RobotBlock* robotArray = robots.getRobotData();
    robotFinders[robotId]->runFrom(robotArray[robotId].getCurrentLocation());
}

// Distance from every location to the nearest working charging station.
// Roads work both ways, so one search that starts from all stations is enough.
void Dispatcher::refreshChargerDistances() {
    chargerFinder->runFromWorkingChargers();
}

// Battery rule: route to the request + the work + the way to a charger afterwards.
// If no working charger can be reached from the request, the last part is left out.
bool Dispatcher::hasEnoughBattery(int battery, int routeCost, int duration, int requestLocation) const {
    int chargerCost = 0;

    if (chargerFinder->canReach(requestLocation)) {
        chargerCost = chargerFinder->getDistance(requestLocation);
    }

    int needed = routeCost * batteryPerCost + duration * batteryPerWork + chargerCost * batteryPerCost;
    return needed <= battery;
}

// Picks the nearest free robot that can do the request and has enough battery.
// Equal distance: the lower robot id wins. Returns -1 if nobody can take it now.
int Dispatcher::chooseRobot(int requestId) {
    RobotBlock* robotArray = robots.getRobotData();
    RequestBlock* requestArray = requests.getRequestData();

    string category = requestArray[requestId].getCategory();
    int location = requestArray[requestId].getLocation();
    int duration = requestArray[requestId].getDuration();

    int bestRobot = -1;
    int bestDistance = NO_PATH;

    for (int id = 1; id <= robotCount; id++) {
        if (robotArray[id].getState() != "AVAILABLE") {
            continue;
        }
        if (!canServe(id, category)) {
            continue;
        }
        if (!robotFinders[id]->canReach(location)) {
            continue;
        }

        int routeCost = robotFinders[id]->getDistance(location);
        if (!hasEnoughBattery(robotArray[id].getCurrentBattery(), routeCost, duration, location)) {
            continue;
        }

        if (routeCost < bestDistance) {
            bestDistance = routeCost;
            bestRobot = id;
        }
    }

    return bestRobot;
}
