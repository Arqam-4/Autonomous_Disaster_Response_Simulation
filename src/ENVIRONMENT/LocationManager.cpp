#include"LocationManager.h"

LocationManager::LocationManager() {
	count = 0;
	maxLocId = -1;
	idToIndex = 0;
	ids = 0;
	names = 0;
	types = 0;

}

LocationManager::~LocationManager() {
	
	clear();
}

void LocationManager::clear() {
	delete[] idToIndex;
	delete[] ids;
	delete[] names;
	delete[] types;
	idToIndex = 0;
	ids = 0;
	names = 0;
	types = 0;
	count = 0;
	maxLocId = -1;

}
//Building the location records

bool LocationManager::build(const Maplocation* locs, int n) {

	if (n <= 0 || locs == 0)
		return false;

	int maxId = 0;
	for (int i = 0; i < n; i++) {
		if (locs[i].id < 0 || locs[i].id > maxid)
			return false;
		if (locs[i].id > maxId)
			maxId = locs[i].id;

	}

	count = n;
	maxLocId = maxId;
	idToIndex = new int[maxLocId + 1];
	for (int i = 0; i <= maxLocId; i++)
		idToIndex[i] = -1;
	ids = new int[count];
	names = new char[count * namelen];
	types = new int[count];

	for (int i = 0; i < count; i++) {
		int id = locs[i].id;
		if (idToIndex[id] != -1) {          // duplicate ID
			clear();
			return false;
		}
		int type = parseLocationType(locs[i].type);
		if (type == locUnknown) {           // unrecognised type text
			clear();
			return false;
		}
		idToIndex[id] = i;
		ids[i] = id;
		types[i] = type;

		int k = 0;
		while (k < namelen - 1 && locs[i].name[k] != '\0') {
			names[i * namelen + k] = locs[i].name[k];
			k++;
		}
		names[i * namelen + k] = '\0';
	}
	return true;
}

int LocationManager::getCount() const { return count; }

int LocationManager::getIndex(int id) const {
	if (idToIndex == 0 || id < 0 || id > maxLocId)
		return -1;
	return idToIndex[id];
}

bool LocationManager::isValidLocation(int id) const {
	return getIndex(id) != -1;
}

int LocationManager::getIdAt(int index) const {
	if (index < 0 || index >= count) return -1;
	return ids[index];
}

const char* LocationManager::getName(int id) const {
	int index = getIndex(id);
	if (index < 0) return "INVALID";
	return names + index * namelen;
}

int LocationManager::getType(int id) const {
	int index = getIndex(id);
	if (index < 0) return locUnknown;
	return types[index];
}

const char* LocationManager::getTypeName(int id) const {
	return locationTypeToString(getType(id));
}

bool LocationManager::isChargingStation(int id) const {
	return getType(id) == locCharging;
}

int LocationManager::getTypeAtIndex(int index) const {
	if (index < 0 || index >= count) 
		return locUnknown;
	return types[index];
}
