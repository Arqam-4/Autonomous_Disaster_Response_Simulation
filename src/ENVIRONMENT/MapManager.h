#pragma once

#include "MapTypes.h"
#include "Graph.h"
#include "LocationManager.h"
#include "RoadManager.h"
#include "StationManager.h"
#include "PathFinder.h"
#include "Reachability.h"
#include "PathValidator.h"

#include "File_I/LocationData_I.h"
#include "File_I/ConnectionData_I.h"

class MapManager {
private:

	Graph graph;
	LocationManager locations;
	RoadManager roads;
	StationManager stations;
	PathFinder finder;
	Reachability reach;
	PathValidator validator;

	bool built;

	bool idsToIndexes(const int* ids, int length, int* indexes) const;

public:
	MapManager();
	~MapManager();

	bool buildFromInput(LocationData& locData, ConnectionData& connData);

	bool build(const Maplocation* locs, int nLoc, const MapConnectioninput* conns, int nConn);

	void clear();

	bool isBuilt();

	int getLocationCount();
	bool isValidLocation(int locId);
	const char* getLocationName(int locId);
	int getLocationType(int locId);
	const char* getLocationTypeName(int locId);
	bool isChargingStation(int locId);
	int getLocationIndex(int locId);
	int getLocationIdAt(int index);

	int countTotalRoads();
	int countOpenRoads();
	int countBlockedRoads();
	bool isValidConnection(int connId);
	int getConnectionIdAt(int index);
	int getRoadFrom(int connId);
	int getRoadTo(int connId);
	int getRoadCost(int connId);
	bool isRoadOpen(int connId);

	int roadExists(int locA, int locB, bool onlyOpen = false);

	int getNeighbours(int locId, int* out, int maxSize, bool onlyOpen) const;

	int blockRoad(int connId);
	int unblockRoad(int connId);

	bool isStationAvailable(int locId);

	int stationDown(int locId);
	int stationUp(int locId);

	bool isReachable(int srcId, int dstId);

	bool findShortestPath(int srcId, int dstId, int* pathOut, int maxSize,int& pathLength, int& totalCost);

	bool findAlternativePath(int currentId, int dstId, int* pathOut, int maxSize,int& pathLength, int& totalCost);

	bool isPathValid(const int* pathIds, int length);

	int computePathCost(const int* pathIds, int length);

	bool findNearestAvailableCharger(int srcId, int& stationId, int& cost);

	void printMap() const;
};