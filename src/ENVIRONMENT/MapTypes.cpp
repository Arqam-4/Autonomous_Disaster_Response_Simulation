#include "MapTypes.h"
#include <cstring>

// conversion to code
int parseLocationType(const char* text) {
	if (text == 0)
		return locUnknown;
	if (strcmp(text, "JUNCTION") == 0) 
		return locJunction;
	if (strcmp(text, "BUILDING") == 0) 
		return locBuilding;
	if (strcmp(text, "HOSPITAL") == 0) 
		return locHospital;
	if (strcmp(text, "DEPOT") == 0)
		return locDepot;
	if (strcmp(text, "CHARGING") == 0) 
		return locCharging;
	if (strcmp(text, "COMMAND") == 0)
		return locCommand;
	return locUnknown;
}

// conversion to readable text
const char* locationTypeToString(int type) {
	switch (type) {
	case locJunction:
		return "JUNCTION";
	case locBuilding: 
		return "BUILDING";
	case locHospital: 
		return "HOSPITAL";
	case locDepot:    
		return "DEPOT";
	case locCharging: 
		return "CHARGING";
	case locCommand: 
		return "COMMAND";
	default: 
		return "INVALID";
	}
}

/*bool build(LocationManager* l) {
	clear();
	if (l == 0 || l->getCount() <= 0)
		return false;
	locations = l;
	count = l->getCount();
	available = new bool[count];
	for (int i = 0; i < count; i++)
		available[i] = (l->getTypeAtIndex(i) == locCharging);
	return true;
}*/

const char* roadResultToString(int result) {
	switch (result) {
	case roadOk:            
		return "OK";
	case roadInvalidId: 
		return "INVALID CONNECTION ID";
	case roadAlreadyBlocked:
		return "ALREADY BLOCKED";
	case roadAlreadyOpen: 
		return "ALREADY OPEN";
	default:         
		return "UNKNOWN";
	}
}

const char* stationResultToString(int result) {
	switch (result) {
	case stationOk:     
		return "OK";
	case stationInvalidId:  
		return "INVALID LOCATION ID";
	case stationNotCharging: 
		return "NOT A CHARGING STATION";
	case stationAlreadyDown:
		return "ALREADY DOWN";
	case stationAlreadyUp:    
		return "ALREADY UP";
	default: 
		return "UNKNOWN";
	}
}

// +ve cost as per dijikstra
bool isValidCost(int cost) {
	return cost > 0;
}