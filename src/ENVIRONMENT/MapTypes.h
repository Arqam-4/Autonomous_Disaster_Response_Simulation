#pragma once

// declaring constant values that is needed to be used

const  int namelen = 32;
const int typelen = 16;
const long long distinf = 999999999l;
const bool found = 0;
const int maxid = 100000000;

//Numeric codes for location types

const int locJunction = 0;
const int locBuilding = 1;
const int locHospital = 2;
const int locDepot = 3;
const int locCharging = 4;
const int locCommand = 5;
const int locUnknown = 6;

//status of road showing

const int roadOk = 0;
const int roadInvalidId = 1;
const int roadAlreadyBlocked = 2;
const int roadAlreadyOpen = 3;

//station down and up showing

const int stationOk = 0;
const int stationInvalidId = 1;
const int stationNotCharging = 2;
const int stationAlreadyDown = 3;
const int stationAlreadyUp = 4;

//Holds location record
/* Acts as a location records that identifies the id and place of locations that are connecting
id unique number given, name is name of location, type is place type*/

class Maplocation {
public:
	int id;
	char name[namelen];
	char type[typelen];
};

/* about Edge stating id of one end (a) other end (b), and connection id for BLOCKED AND UNBLOCKED
usage*/

class MapConnectioninput {
public:
	int  id;
	int  a;
	int  b;
	int  cost; //Cost finding by Dijikstra
	bool open;
};

/* Important in finding whether path exists and if exists then comparing costs to find min */

class PathResult {
	public:
	bool found;
	int* path;
	int  pathLength;
	int  totalCost;
};

//Helper functions

//convert text to loc code
int parseLocationType(const char* text);

//loc code back to readable text
const char* locationTypeToString(int type);

//converts result code of road to msg
const char* roadResultToString(int result);

//convert result code of station to msg
const char* stationResultToString(int result);

// returns true if cost>0
bool isValidCost(int cost);