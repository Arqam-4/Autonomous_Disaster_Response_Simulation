#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <string>
#include "File_I/LocationData_I.h"
#include "File_I/ConnectionData_I.h"
using namespace std;

class Environment {
private:
    LocationData& locations;
    ConnectionData& connections;
    bool* stationDown;
    int locationCount;

public:
    Environment(LocationData& locationData, ConnectionData& connectionData);
    ~Environment();
    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;

    int getLocationCount() const;
    int getRoadCount() const;
    bool isLocation(int locationId) const;
    string getLocationName(int locationId) const;
    string getLocationType(int locationId) const;

    bool isRoadOpen(int connectionId) const;
    void setRoadOpen(int connectionId, bool isOpen);
    ConnectionBlock* getFirstRoad(int locationId) const;

    bool isChargingStation(int locationId) const;
    bool isStationWorking(int locationId) const;
    void setStationDown(int locationId, bool isDown);
};

#endif
