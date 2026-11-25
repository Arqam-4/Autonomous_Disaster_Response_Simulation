#include "MapManager.h"
#include <iostream>

using namespace std;

static void copyText(char* dest, const string& text, int size) {
	int i = 0;
	while (i < size - 1 && i < (int)text.size()) {
		dest[i] = text[i];
		i++;
	}
	dest[i] = '\0';
}

MapManager::MapManager() {
	built = false;
}

MapManager::~MapManager() {
	clear();
}

void MapManager::clear() {
	finder.clear();
	reach.clear();
	stations.clear();
	roads.clear();
	locations.clear();
	graph.clear();
	built = false;
}

bool MapManager::isBuilt() {
	return built;
}

bool MapManager::build(const Maplocation* locs, int nLoc,const MapConnectioninput* conns, int nConn) {
	clear();

	if (!locations.build(locs, nLoc)) {
		clear();
		return false;
	}

	if (!graph.init(nLoc, nConn)) {
		clear();
		return false;
	}

	if (!roads.build(&graph, &locations, conns, nConn)) {
		clear();
		return false;
	}

	if (!stations.build(&locations)) {
		clear();
		return false;
	}

	if (!finder.init(&graph) || !reach.init(&graph)) {
		clear();
		return false;
	}
	validator.init(&graph);

	built = true;
	return true;
}

bool MapManager::buildFromInput(LocationData& locData, ConnectionData& connData) {

	int nLoc = locData.getCount();
	int nConn = connData.getConnectionCapacity();

	if (nLoc <= 0 || nConn <= 0) {
		cout << "map cannot be built" << endl;
		return false;
	}

	Maplocation* locs = new Maplocation[nLoc];
	for (int i = 0; i < nLoc; i++) {
		locs[i].id = locData.getLocId(i);
		copyText(locs[i].name, locData.getLocName(i), namelen);
		copyText(locs[i].type, locData.getLocType(i), typelen);
	}

	MapConnectioninput* conns = new MapConnectioninput[nConn];
	bool* alreadyTaken = new bool[nConn + 1];
	for (int i = 0; i <= nConn; i++) {
		alreadyTaken[i] = false;
	}

	int roadsFound = 0;
	for (int loc = 1; loc <= nLoc; loc++) {
		const ConnectionBlock* b = connData.getList(loc).getHead();
		while (b != nullptr) {
			int connId = b->getConnectionId();
			if (connId >= 1 && connId <= nConn && !alreadyTaken[connId]) {
				alreadyTaken[connId] = true;
				conns[connId - 1].id = connId;
				conns[connId - 1].a = loc;
				conns[connId - 1].b = b->getNeighbourId();
				conns[connId - 1].cost = (int)(b->getCost() + 0.5f);
				conns[connId - 1].open = connData.getConnectionStatus(connId);
				roadsFound++;
			}
			b = b->getNext();
		}
	}

	bool ok = false;
	if (roadsFound == nConn) {
		ok = build(locs, nLoc, conns, nConn);
	}
	else {
		cout << "some roads of the input could not be read" << endl;
	}

	delete[] locs;
	delete[] conns;
	delete[] alreadyTaken;
	return ok;
}

int MapManager::getLocationCount() { 
	return locations.getCount();
}
bool MapManager::isValidLocation(int locId)
{ return locations.isValidLocation(locId);
}
const char* MapManager::getLocationName(int locId) { 
	return locations.getName(locId); 
}
int MapManager::getLocationType(int locId){ 
	return locations.getType(locId); 
}
const char* MapManager::getLocationTypeName(int locId) { 
	return locations.getTypeName(locId);
}
bool MapManager::isChargingStation(int locId) { 
	return locations.isChargingStation(locId);
}
int MapManager::getLocationIndex(int locId) { 
	return locations.getIndex(locId);
}
int MapManager::getLocationIdAt(int index){ 
	return locations.getIdAt(index);
}

int MapManager::countTotalRoads() { 
	return roads.getCount(); 
}
int MapManager::countOpenRoads() { 
	return roads.countOpen(); 
}
int MapManager::countBlockedRoads() { 
	return roads.countBlocked(); 
}
bool MapManager::isValidConnection(int connId)  {
	return roads.isValidConnection(connId); 
}
int MapManager::getConnectionIdAt(int index){ return roads.getIdAt(index); 
}
int MapManager::getRoadFrom(int connId) { 
	return roads.getFrom(connId); 
}
int MapManager::getRoadTo(int connId){
	return roads.getTo(connId); 
}
int MapManager::getRoadCost(int connId) 
{ return roads.getCost(connId); 
}
bool MapManager::isRoadOpen(int connId){ 
	return roads.isOpen(connId); 
}

int MapManager::roadExists(int locA, int locB, bool onlyOpen) {
	return roads.roadExists(locA, locB, onlyOpen);
}

int MapManager::getNeighbours(int locId, int* out, int maxSize, bool onlyOpen) const {
	return roads.getNeighbours(locId, out, maxSize, onlyOpen);
}

int MapManager::blockRoad(int connId) { 
	return roads.blockRoad(connId); 
}
int MapManager::unblockRoad(int connId) {
	return roads.unblockRoad(connId); 
}

bool MapManager::isStationAvailable(int locId){
	return stations.isStationAvailable(locId); 
}
int MapManager::stationDown(int locId) {
	return stations.stationDown(locId); 
}
int MapManager::stationUp(int locId) {
	return stations.stationUp(locId); 
}

bool MapManager::isReachable(int srcId, int dstId) {
	if (!built) return false;
	int src = locations.getIndex(srcId);
	int dst = locations.getIndex(dstId);
	if (src < 0 || dst < 0) return false;

	return reach.isReachable(src, dst);
}

bool MapManager::findShortestPath(int srcId, int dstId, int* pathOut, int maxSize,
	int& pathLength, int& totalCost) {

	pathLength = 0;
	totalCost = -1;
	if (!built || pathOut == nullptr || maxSize <= 0) return false;

	int src = locations.getIndex(srcId);
	int dst = locations.getIndex(dstId);
	if (src < 0 || dst < 0) return false;

	int n = locations.getCount();
	int* indexPath = new int[n];

	int len = 0;
	int cost = -1;
	bool found = finder.findShortestPath(src, dst, indexPath, n, len, cost);

	if (found && len <= maxSize) {
		for (int i = 0; i < len; i++) {
			pathOut[i] = locations.getIdAt(indexPath[i]);
		}
		pathLength = len;
		totalCost = cost;
	}
	else {
		found = false;
	}

	delete[] indexPath;
	return found;
}

bool MapManager::findAlternativePath(int currentId, int dstId, int* pathOut, int maxSize,
	int& pathLength, int& totalCost) {
	return findShortestPath(currentId, dstId, pathOut, maxSize, pathLength, totalCost);
}

bool MapManager::idsToIndexes(const int* ids, int length, int* indexes) const {
	for (int i = 0; i < length; i++) {
		indexes[i] = locations.getIndex(ids[i]);
		if (indexes[i] < 0) return false;
	}
	return true;
}

int MapManager::computePathCost(const int* pathIds, int length) {
	if (!built || pathIds == nullptr || length <= 0) return -1;

	int* indexPath = new int[length];
	int cost = -1;
	if (idsToIndexes(pathIds, length, indexPath)) {
		cost = validator.computePathCost(indexPath, length);
	}
	delete[] indexPath;
	return cost;
}

bool MapManager::isPathValid(const int* pathIds, int length) {
	return computePathCost(pathIds, length) >= 0;
}

bool MapManager::findNearestAvailableCharger(int srcId, int& stationId, int& cost) {
	stationId = -1;
	cost = -1;
	if (!built) 
		return false;

	int src = locations.getIndex(srcId);
	if (src < 0) 
		return false;

	finder.runDijkstra(src, -1);

	int best = -1;
	for (int i = 0; i < locations.getCount(); i++) {
		if (locations.getTypeAtIndex(i) != locCharging)
			continue;
		if (!stations.isStationAvailableAtIndex(i)) 
			continue;
		if (finder.getDistance(i) >= distinf)
			continue;
		if (best == -1 || finder.getDistance(i) < finder.getDistance(best)) {
			best = i;
		}
	}

	if (best == -1) return false;
	stationId = locations.getIdAt(best);
	cost = finder.getDistance(best);
	return true;
}

void MapManager::printMap() const {
	if (!built) {
		cout << "Map not built." << endl;
		return;
	}

	cout << "========== MAP ==========" << endl;
	cout << "Locations: " << locations.getCount() << endl;
	cout << "Roads: " << roads.getCount() << " (" << roads.countOpen() << " open, "
		<< roads.countBlocked() << " blocked)" << endl << endl;

	for (int i = 0; i < locations.getCount(); i++) {
		int id = locations.getIdAt(i);
		cout << "[" << id << "] " << locations.getName(id) << " (" << locations.getTypeName(id) << ")";
		if (locations.getTypeAtIndex(i) == locCharging) {
			cout << (stations.isStationAvailableAtIndex(i) ? "  UP" : "  DOWN");
		}
		cout << endl;

		for (int e = graph.getFirstEntry(i); e != -1; e = graph.getNextEntry(e)) {
			int road = graph.getEntryConn(e);
			cout << "    -> " << locations.getIdAt(graph.getEntryTo(e))
				<< "  (road " << roads.getIdAt(road)
				<< ", cost " << graph.getEdgeCost(road)
				<< ", " << (graph.isEdgeOpen(road) ? "OPEN" : "BLOCKED") << ")" << endl;
		}
	}
}