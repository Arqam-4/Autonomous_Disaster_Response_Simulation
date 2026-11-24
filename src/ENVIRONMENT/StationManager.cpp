#include "StationManager.h"

StationManager::StationManager() {
	locations = 0;
	count = 0;
	available = 0;
}

StationManager::~StationManager() {
	clear();
}

void StationManager::clear() {
	delete[] available;
	available = 0;
	locations = 0;
	count = 0;
}


bool StationManager::build(LocationManager* l) {
	clear();
	if (l == 0 || l->getCount() <= 0)
		return false;
	locations = l;
	count = l->getCount();
	available = new bool[count];
	for (int i = 0; i < count; i++)
		available[i] = (l->getTypeAtIndex(i) == locCharging);
	return true;
}

bool StationManager::isStationAvailable(int locId) const {
	if (locations == 0) 
		return false;
	int index = locations->getIndex(locId);
	if (index < 0)
		return false;
	if (locations->getTypeAtIndex(index) != locCharging) 
		return false;
	return available[index];
}

bool StationManager::isStationAvailableAtIndex(int index) const {
	if (index < 0 || index >= count) 
		return false;
	if (locations->getTypeAtIndex(index) != locCharging)
		return false;
	return available[index];
}

int StationManager::stationDown(int locId) {
	if (locations == 0) 
		return stationInvalidId;
	int index = locations->getIndex(locId);
	if (index < 0) 
		return stationInvalidId;
	if (locations->getTypeAtIndex(index) != locCharging)
		return stationNotCharging;
	if (!available[index]) 
		return stationAlreadyDown;
	available[index] = false;
	return stationOk;
}

int StationManager::stationUp(int locId) {
	if (locations == 0) return stationInvalidId;
	int index = locations->getIndex(locId);
	if (index < 0) return stationInvalidId;
	if (locations->getTypeAtIndex(index) != locCharging) return stationNotCharging;
	if (available[index]) return stationAlreadyUp;
	available[index] = true;
	return stationOk;
}

int StationManager::countAvailableStations() const {
	int n = 0;
	for (int i = 0; i < count; i++)
		if (isStationAvailableAtIndex(i))
			n++;
	return n;
}