#include "RoadManager.h"

RoadManager::RoadManager() {
	graph = 0;
	locations = 0;
	count = 0;
	maxConnId = -1;
	idToIndex = 0;
	ids = 0;
}

RoadManager::~RoadManager() {
	
}

void RoadManager::clear() {
	delete[] idToIndex;
	delete[] ids;
	idToIndex = 0;
	ids = 0;
	graph = 0;
	locations = 0;
	count = 0;
	maxConnId = -1;
}

// fills the Graph with all roads and stores the ID <-> index tables
bool RoadManager::build(Graph* g, LocationManager* l, const MapConnectioninput* conns, int n) {
	clear();
	if (g == 0 || l == 0 || n < 0)
		return false;
	if (n > 0 && conns == 0)
		return false;

	int maxId = -1;
	for (int i = 0; i < n; i++) {
		if (conns[i].id < 0 || conns[i].id > maxid)
			return false;
		if (conns[i].id > maxId)
			maxId = conns[i].id;
	}

	graph = g;
	locations = l;
	count = n;
	maxConnId = maxId;

	int tableSize = maxConnId + 1 > 0 ? maxConnId + 1 : 1;
	idToIndex = new int[tableSize];
	for (int i = 0; i < tableSize; i++)
		idToIndex[i] = -1;
	ids = new int[n > 0 ? n : 1];

	for (int i = 0; i < n; i++) {
		int id = conns[i].id;
		if (idToIndex[id] != -1) {               
			clear();
			return false;
		}
		int a = locations->getIndex(conns[i].a);
		int b = locations->getIndex(conns[i].b);
		if (a < 0 || b < 0) {                      
			clear();
			return false;
		}
		if (!isValidCost(conns[i].cost)) {
			clear();
			return false;
		}
		idToIndex[id] = i;
		ids[i] = id;
		if (!graph->addEdge(i, a, b, conns[i].cost, conns[i].open)) {
			clear();
			return false;
		}
	}
	return true;
}

int RoadManager::getCount() const { return count; }

int RoadManager::getIndex(int connId) const {
	if (idToIndex == 0 || connId < 0 || connId > maxConnId)
		return -1;
	return idToIndex[connId];
}

bool RoadManager::isValidConnection(int connId) const {
	return getIndex(connId) != -1;
}

int RoadManager::getIdAt(int edgeIndex) const {
	if (edgeIndex < 0 || edgeIndex >= count) return -1;
	return ids[edgeIndex];
}

int RoadManager::getFrom(int connId) const {
	int index = getIndex(connId);
	if (index < 0) return -1;
	return locations->getIdAt(graph->getEdgeFrom(index));
}

int RoadManager::getTo(int connId) const {
	int index = getIndex(connId);
	if (index < 0) return -1;
	return locations->getIdAt(graph->getEdgeTo(index));
}

int RoadManager::getCost(int connId) const {
	int index = getIndex(connId);
	if (index < 0) return -1;
	return graph->getEdgeCost(index);
}

bool RoadManager::isOpen(int connId) const {
	int index = getIndex(connId);
	if (index < 0) return false;
	return graph->isEdgeOpen(index);
}

// returns the connection ID of the cheapest direct road between two locations, or -1
int RoadManager::roadExists(int locA, int locB, bool onlyOpen) const {
	if (graph == 0) return -1;
	int a = locations->getIndex(locA);
	int b = locations->getIndex(locB);
	if (a < 0 || b < 0) return -1;

	int best = -1;
	for (int e = graph->getFirstEntry(a); e != -1; e = graph->getNextEntry(e)) {
		if (graph->getEntryTo(e) != b) continue;
		int c = graph->getEntryConn(e);
		if (onlyOpen && !graph->isEdgeOpen(c)) continue;
		if (best == -1 || graph->getEdgeCost(c) < graph->getEdgeCost(best))
			best = c;
	}
	if (best == -1) return -1;
	return ids[best];
}

// writes the neighbouring location IDs into out[]; returns how many were written
int RoadManager::getNeighbours(int locId, int* out, int maxSize, bool onlyOpen) const {
	if (graph == 0 || out == 0 || maxSize <= 0) return 0;
	int u = locations->getIndex(locId);
	if (u < 0) return 0;

	int n = 0;
	for (int e = graph->getFirstEntry(u); e != -1 && n < maxSize; e = graph->getNextEntry(e)) {
		if (onlyOpen && !graph->isEdgeOpen(graph->getEntryConn(e))) continue;
		out[n++] = locations->getIdAt(graph->getEntryTo(e));
	}
	return n;
}

int RoadManager::countOpen() const {
	if (graph == 0) return 0;
	int n = 0;
	for (int i = 0; i < count; i++)
		if (graph->isEdgeOpen(i)) n++;
	return n;
}

int RoadManager::countBlocked() const {
	return count - countOpen();
}

int RoadManager::blockRoad(int connId) {
	int index = getIndex(connId);
	if (index < 0) return roadInvalidId;
	if (!graph->isEdgeOpen(index)) return roadAlreadyBlocked;
	graph->setEdgeOpen(index, false);
	return roadOk;
}

int RoadManager::unblockRoad(int connId) {
	int index = getIndex(connId);
	if (index < 0) return roadInvalidId;
	if (graph->isEdgeOpen(index)) return roadAlreadyOpen;
	graph->setEdgeOpen(index, true);
	return roadOk;
}