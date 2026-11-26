#include "Environment.h"

Environment::Environment(LocationData& locationData, ConnectionData& connectionData) : locations(locationData), connections(connectionData) {
    locationCount = locations.getCount();
    stationDown = new bool[locationCount + 1];

    for (int i = 0; i <= locationCount; i++) {
        stationDown[i] = false;
    }
}

Environment::~Environment() {
    delete[] stationDown;
}

int Environment::getLocationCount() const {
    return locationCount;
}

int Environment::getRoadCount() const {
    return connections.getConnectionCapacity();
}

bool Environment::isLocation(int locationId) const {
    return locationId >= 1 && locationId <= locationCount;
}

string Environment::getLocationName(int locationId) const {
    if (!isLocation(locationId)) {
        return "unknown";
    }
    return locations.getLocName(locationId - 1);
}

string Environment::getLocationType(int locationId) const {
    if (!isLocation(locationId)) {
        return "unknown";
    }
    return locations.getLocType(locationId - 1);
}

bool Environment::isRoadOpen(int connectionId) const {
    if (connectionId < 1 || connectionId > getRoadCount()) {
        return false;
    }
    return connections.getConnectionStatus(connectionId);
}

void Environment::setRoadOpen(int connectionId, bool isOpen) {
    if (connectionId < 1 || connectionId > getRoadCount()) {
        return;
    }
    connections.setConnectionStatus(connectionId, isOpen);
}

ConnectionBlock* Environment::getFirstRoad(int locationId) const {
    if (!isLocation(locationId)) {
        return nullptr;
    }
    return connections.getList(locationId).getHead();
}

bool Environment::isChargingStation(int locationId) const {
    return getLocationType(locationId) == "CHARGING";
}

bool Environment::isStationWorking(int locationId) const {
    if (!isChargingStation(locationId)) {
        return false;
    }
    return !stationDown[locationId];
}

void Environment::setStationDown(int locationId, bool isDown) {
    if (!isChargingStation(locationId)) {
        return;
    }
    stationDown[locationId] = isDown;
}
