#include"MapManager_I.h"
#include<fstream>
#include<cstdlib>

using namespace std;

// constructor
MapManager::MapManager(ConnectionData& c, LocationData& l)
	: conn(c), loc(l), locationCount(0), connectionCount(0),
	head(nullptr), nextEntry(nullptr), entryTo(nullptr), entryConn(nullptr),
	edgeFrom(nullptr), edgeTo(nullptr), edgeCost(nullptr),
	roadOpen(nullptr), stationAvail(nullptr) {}

// releases memory
void MapManager::freeAll() {
	delete[] head;
	delete[] nextEntry;
	delete[] entryTo;
	delete[] entryConn;
	delete[] edgeFrom;
	delete[] edgeTo;
	delete[] edgeCost;
	delete[] roadOpen;
	delete[] stationAvail;
	head = nullptr;
	nextEntry = nullptr;
	entryTo = nullptr;
	entryConn = nullptr;
	edgeFrom = nullptr;
	edgeTo = nullptr;
	edgeCost = nullptr;
	roadOpen = nullptr;
	stationAvail = nullptr;
}

// destructor
MapManager::~MapManager() {
	freeAll();
}

// builds graph from file
bool MapManager::Build(string filePath) {

	if (head != nullptr) {
		return 1;
	}

	locationCount = loc.getCount();
	connectionCount = conn.getConnectionCapacity();

	if (locationCount <= 0 || connectionCount <= 0) {
		cout << "Map cannot be built, input not loaded" << endl;
		return 0;
	}

	ifstream file(filePath);
	if (!file.is_open()) {
		cout << "Map cannot open file" << endl;
		return 0;
	}

	string word;
	bool found = 0;
	while (file >> word) {
		if (word[0] == '#') {
			file.ignore(1000, '\n');
			continue;
		}
		if (word == "CONNECTIONS") {
			found = 1;
			break;
		}
	}

	int fileCount = 0;
	file >> fileCount;
	if (!found || file.fail() || fileCount != connectionCount) {
		cout << "Map found invalid connection section" << endl;
		return 0;
	}

	head = new int[locationCount + 1];
	nextEntry = new int[2 * connectionCount];
	entryTo = new int[2 * connectionCount];
	entryConn = new int[2 * connectionCount];
	edgeFrom = new int[connectionCount + 1];
	edgeTo = new int[connectionCount + 1];
	edgeCost = new int[connectionCount + 1];
	roadOpen = new bool[connectionCount + 1];
	stationAvail = new bool[locationCount + 1];

	for (int i = 0; i <= locationCount; i++) {
		head[i] = -1;
		stationAvail[i] = 1;
	}
	for (int i = 0; i <= connectionCount; i++) {
		edgeFrom[i] = 0;
		edgeTo[i] = 0;
		edgeCost[i] = 0;
		roadOpen[i] = 0;
	}

	int entry = 0;

	for (int i = 0; i < connectionCount; i++) {

		string idStr;
		file >> idStr;
		while (!file.fail() && idStr[0] == '#') {
			file.ignore(1000, '\n');
			file >> idStr;
		}

		int a = 0;
		int b = 0;
		int cost = 0;
		string status;
		file >> a >> b >> cost >> status;

		int id = atoi(idStr.c_str());

		if (file.fail() || id < 1 || id > connectionCount || edgeFrom[id] != 0
			|| !isValidLocation(a) || !isValidLocation(b) || cost <= 0
			|| (status != "OPEN" && status != "BLOCKED")) {
			cout << "Map found invalid connection record" << endl;
			freeAll();
			return 0;
		}

		edgeFrom[id] = a;
		edgeTo[id] = b;
		edgeCost[id] = cost;
		roadOpen[id] = (status == "OPEN");

		entryTo[entry] = b;
		entryConn[entry] = id;
		nextEntry[entry] = head[a];
		head[a] = entry;
		entry++;

		entryTo[entry] = a;
		entryConn[entry] = id;
		nextEntry[entry] = head[b];
		head[b] = entry;
		entry++;
	}

	return 1;
}

// checks location id
bool MapManager::isValidLocation(int locId) const {
	return (locId >= 1 && locId <= locationCount);
}

// checks connection id
bool MapManager::isValidConnection(int connId) const {
	return (connId >= 1 && connId <= connectionCount);
}

// returns location name
string MapManager::getLocationName(int locId) const {
	if (!isValidLocation(locId)) return "";
	return loc.getLocName(locId - 1);
}

// returns location type
string MapManager::getLocationType(int locId) const {
	if (!isValidLocation(locId)) return "";
	return loc.getLocType(locId - 1);
}

// checks charging type
bool MapManager::isChargingStation(int locId) const {
	if (!isValidLocation(locId)) return 0;
	return loc.getLocType(locId - 1) == "CHARGING";
}

// returns road start
int MapManager::getRoadFrom(int connId) const {
	if (!isValidConnection(connId) || head == nullptr) return -1;
	return edgeFrom[connId];
}

// returns road end
int MapManager::getRoadTo(int connId) const {
	if (!isValidConnection(connId) || head == nullptr) return -1;
	return edgeTo[connId];
}

// returns road cost
int MapManager::getRoadCost(int connId) const {
	if (!isValidConnection(connId) || head == nullptr) return -1;
	return edgeCost[connId];
}

// checks road status
bool MapManager::isRoadOpen(int connId) const {
	if (!isValidConnection(connId) || head == nullptr) return 0;
	return roadOpen[connId];
}

// finds connecting road
int MapManager::roadExists(int a, int b) const {
	if (!isValidLocation(a) || !isValidLocation(b) || head == nullptr) return 0;

	for (int e = head[a]; e != -1; e = nextEntry[e]) {
		if (entryTo[e] == b) {
			return entryConn[e];
		}
	}
	return 0;
}

// lists neighbours
int MapManager::getNeighbours(int locId, int* out, int maxOut, bool onlyOpen) const {
	if (!isValidLocation(locId) || out == nullptr || head == nullptr) return 0;

	int written = 0;
	for (int e = head[locId]; e != -1 && written < maxOut; e = nextEntry[e]) {
		if (!onlyOpen || roadOpen[entryConn[e]]) {
			out[written] = entryTo[e];
			written++;
		}
	}
	return written;
}

// first list entry
int MapManager::getFirstEntry(int locId) const {
	if (!isValidLocation(locId) || head == nullptr) return -1;
	return head[locId];
}

// next list entry
int MapManager::getNextEntry(int entry) const {
	if (entry < 0 || head == nullptr) return -1;
	return nextEntry[entry];
}

// entry neighbour id
int MapManager::getEntryNeighbour(int entry) const {
	if (entry < 0 || head == nullptr) return -1;
	return entryTo[entry];
}

// entry connection id
int MapManager::getEntryConnection(int entry) const {
	if (entry < 0 || head == nullptr) return -1;
	return entryConn[entry];
}

// breadth first reachability
bool MapManager::isReachable(int src, int dst) const {
	if (!isValidLocation(src) || !isValidLocation(dst) || head == nullptr) return 0;
	if (src == dst) return 1;

	bool* visited = new bool[locationCount + 1];
	int* queue = new int[locationCount + 1];

	for (int i = 0; i <= locationCount; i++) {
		visited[i] = 0;
	}

	int front = 0;
	int back = 0;
	bool found = 0;

	queue[back++] = src;
	visited[src] = 1;

	while (front < back && !found) {
		int u = queue[front++];

		for (int e = head[u]; e != -1; e = nextEntry[e]) {
			int v = entryTo[e];
			if (roadOpen[entryConn[e]] && !visited[v]) {
				if (v == dst) {
					found = 1;
					break;
				}
				visited[v] = 1;
				queue[back++] = v;
			}
		}
	}

	delete[] visited;
	delete[] queue;
	return found;
}

// blocks a road
int MapManager::blockRoad(int connId) {
	if (!isValidConnection(connId) || head == nullptr) return 1;
	if (!roadOpen[connId]) return 2;
	roadOpen[connId] = 0;
	return 0;
}

// restores a road
int MapManager::unblockRoad(int connId) {
	if (!isValidConnection(connId) || head == nullptr) return 1;
	if (roadOpen[connId]) return 2;
	roadOpen[connId] = 1;
	return 0;
}

// station goes down
int MapManager::stationDown(int locId) {
	if (!isValidLocation(locId) || head == nullptr) return 1;
	if (!isChargingStation(locId)) return 3;
	if (!stationAvail[locId]) return 2;
	stationAvail[locId] = 0;
	return 0;
}

// station comes up
int MapManager::stationUp(int locId) {
	if (!isValidLocation(locId) || head == nullptr) return 1;
	if (!isChargingStation(locId)) return 3;
	if (stationAvail[locId]) return 2;
	stationAvail[locId] = 1;
	return 0;
}

// checks station status
bool MapManager::isStationAvailable(int locId) const {
	if (!isValidLocation(locId) || !isChargingStation(locId) || head == nullptr) return 0;
	return stationAvail[locId];
}

// location total
int MapManager::getLocationCount() const {
	return locationCount;
}

// connection total
int MapManager::getConnectionCount() const {
	return connectionCount;
}

// counts open roads
int MapManager::countOpenRoads() const {
	if (head == nullptr) return 0;
	int open = 0;
	for (int i = 1; i <= connectionCount; i++) {
		if (roadOpen[i]) open++;
	}
	return open;
}

// counts blocked roads
int MapManager::countBlockedRoads() const {
	if (head == nullptr) return 0;
	return connectionCount - countOpenRoads();
}

// prints city map
void MapManager::printMap() const {
	cout << "========== CITY MAP ==========" << endl << endl;
	cout << "Locations: " << locationCount << endl;
	cout << "Connections: " << connectionCount << endl << endl;
	cout << "OPEN ROADS: " << countOpenRoads() << endl;
	cout << "BLOCKED ROADS: " << countBlockedRoads() << endl << endl;

	cout << "Charging Stations:" << endl;
	for (int i = 1; i <= locationCount; i++) {
		if (isChargingStation(i)) {
			cout << "Location " << i << " - "
				<< (stationAvail[i] ? "AVAILABLE" : "UNAVAILABLE") << endl;
		}
	}
	cout << endl << "==============================" << endl;
}

// prints one connection
void MapManager::printConnection(int connId) const {
	if (!isValidConnection(connId) || head == nullptr) {
		cout << "Connection " << connId << " does not exist" << endl;
		return;
	}
	cout << "Connection " << connId << ":" << endl;
	cout << "From: " << edgeFrom[connId] << endl;
	cout << "To: " << edgeTo[connId] << endl;
	cout << "Cost: " << edgeCost[connId] << endl;
	cout << "Status: " << (roadOpen[connId] ? "OPEN" : "BLOCKED") << endl;
}
