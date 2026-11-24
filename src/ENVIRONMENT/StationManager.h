#pragma once

#include "MapTypes.h"
#include "LocationManager.h"

class StationManager {
private:
	LocationManager* locations; 
	int count;
	bool* available;

public:

	StationManager();
	~StationManager();

	void clear();
	bool build(LocationManager* l);

	bool isStationAvailable(int locId);
	bool isStationAvailableAtIndex(int index);
	int stationDown(int locId);
	int stationUp(int locId);
	int countAvailableStations();

};