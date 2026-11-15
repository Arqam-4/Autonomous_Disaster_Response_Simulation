#pragma once

#include"ConnectionData_I.h"
#include"LocationData_I.h"

#include <iostream>
#include <string>

using namespace std;

class MapManager {

	ConnectionData& conn;
	LocationData& loc;

	int locationCount;
	int connectionCount;

	int* head;
	int* nextEntry;
	int* entryTo;
	int* entryConn;

	int* edgeFrom;
	int* edgeTo;
	int* edgeCost;
	bool* roadOpen;
	bool* stationAvail;

	void freeAll();

public:

	MapManager(ConnectionData& c, LocationData& l);

	bool Build(string filePath);

	bool isValidLocation(int locId) const;
	bool isValidConnection(int connId) const;

	string getLocationName(int locId) const;
	string getLocationType(int locId) const;
	bool isChargingStation(int locId) const;

	int getRoadFrom(int connId) const;
	int getRoadTo(int connId) const;
	int getRoadCost(int connId) const;
	bool isRoadOpen(int connId) const;
	int roadExists(int a, int b) const;

	int getNeighbours(int locId, int* out, int maxOut, bool onlyOpen) const;

	int getFirstEntry(int locId) const;
	int getNextEntry(int entry) const;
	int getEntryNeighbour(int entry) const;
	int getEntryConnection(int entry) const;

	bool isReachable(int src, int dst) const;

	int blockRoad(int connId);
	int unblockRoad(int connId);

	int stationDown(int locId);
	int stationUp(int locId);
	bool isStationAvailable(int locId) const;

	int getLocationCount() const;
	int getConnectionCount() const;
	int countOpenRoads() const;
	int countBlockedRoads() const;

	void printMap() const;
	void printConnection(int connId) const;

	~MapManager();
};
