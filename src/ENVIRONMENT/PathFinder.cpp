#include "PathFinder.h"

PathFinder::PathFinder() {
	graph = 0;
	numNodes = 0;
	dist = 0;
	prev = 0;
	done = 0;
	environment = 0;
	envNodes = 0;
	eDist = 0;
	ePrev = 0;
	ePrevConn = 0;
	ePrevCost = 0;
	eDone = 0;
}

PathFinder::PathFinder(Environment& env) : PathFinder() {
    environment = &env;
    envNodes = env.getLocationCount() + 1;
    eDist = new int[envNodes];
    ePrev = new int[envNodes];
    ePrevConn = new int[envNodes];
    ePrevCost = new int[envNodes];
    eDone = new bool[envNodes];

    int adjacency = 0;
    for (int id = 1; id < envNodes; id++) {
        for (ConnectionBlock* b = env.getFirstRoad(id); b != 0; b = b->getNext()) {
            adjacency++;
        }
    }
    eHeap.init(adjacency + envNodes + 2);
}

PathFinder::~PathFinder() {
	clear();
	delete[] eDist;
	delete[] ePrev;
	delete[] ePrevConn;
	delete[] ePrevCost;
	delete[] eDone;
}

void PathFinder::clear() {
	delete[] dist;
	delete[] prev;
	delete[] done;
	dist = 0;
	prev = 0;
	done = 0;
	graph = 0;
	numNodes = 0;
}

/*
first clear previous data.
2nd validation of graaph and nodes presence
3rd allocating arrays
4th initializes heap with sufficient capacity
*/

bool PathFinder::init(Graph* g) {
	clear();
	if (g == 0 || g->getNumNodes() <= 0)
		return false;
	graph = g;
	numNodes = g->getNumNodes();
	dist = new int[numNodes];
	prev = new int[numNodes];
	done = new bool[numNodes];
	heap.init(2 * g->getNumEdges() + numNodes + 2);
	return true;
}

/*
Graph validation then finding min cost avoiding blocked roads 
 */


void PathFinder::runDijkstra(int src, int dst) {
	if (graph == 0 || !graph->isValidNode(src))
		return;

	for (int i = 0; i < numNodes; i++) {
		dist[i] = distinf;
		prev[i] = -1;
		done[i] = false;
	}
	heap.clear();
	dist[src] = 0;
	heap.push(0, src);

	int d, u;
	while (heap.pop(d, u)) {
		if (done[u])
			continue;           
		done[u] = true;
		if (u == dst) 
			break;             

		for (int e = graph->getFirstEntry(u); e != -1; e = graph->getNextEntry(e)) {
			int road = graph->getEntryConn(e);
			if (!graph->isEdgeOpen(road))
				continue;   
			int v = graph->getEntryTo(e);
			if (done[v]) 
				continue;
			int nd = d + graph->getEdgeCost(road);
			if (nd < dist[v]) {    
				dist[v] = nd;
				prev[v] = u;
				heap.push(nd, v);
			}
		}
	}
}
// Reconstruct route and find shortest path

bool PathFinder::findShortestPath(int src, int dst, int* pathOut, int maxSize,
	int& pathLength, int& totalCost) {
	pathLength = 0;
	totalCost = -1;
	if (graph == 0 || pathOut == 0 || maxSize <= 0) return false;
	if (!graph->isValidNode(src) || !graph->isValidNode(dst)) return false;

	runDijkstra(src, dst);
	if (dist[dst] >= distinf) 
		return false;      

	int len = 1;
	for (int v = dst; v != src; v = prev[v])
		len++;
	if (len > maxSize) return false;

	int v = dst;
	for (int i = len - 1; i >= 0; i--) {
		pathOut[i] = v;
		v = prev[v];
	}
	pathLength = len;
	totalCost = dist[dst];
	return true;
}

int PathFinder::getDistance(int node) const {
    if (environment != 0) {
        if (eDist == 0 || node < 1 || node >= envNodes) return distinf;
        return eDist[node];
    }
	if (dist == 0 || node < 0 || node >= numNodes) return distinf;
	return dist[node];
}

bool PathFinder::canReach(int node) const {
    return getDistance(node) < distinf;
}

void PathFinder::resetEnvSearch() {
    for (int i = 0; i < envNodes; i++) {
        eDist[i] = distinf;
        ePrev[i] = -1;
        ePrevConn[i] = -1;
        ePrevCost[i] = 0;
        eDone[i] = false;
    }
    eHeap.clear();
}

// Dijkstra over the environment roads, skipping closed roads.
void PathFinder::spreadEnv() {
    int d, u;
    while (eHeap.pop(d, u)) {
        if (eDone[u]) {
            continue;
        }
        eDone[u] = true;

        for (ConnectionBlock* b = environment->getFirstRoad(u); b != 0; b = b->getNext()) {
            int v = b->getNeighbourId();
            int road = b->getConnectionId();
            if (v < 1 || v >= envNodes || eDone[v] || !environment->isRoadOpen(road)) {
                continue;
            }
            int cost = (int)(b->getCost() + 0.5f);
            int nd = d + cost;
            if (nd < eDist[v]) {
                eDist[v] = nd;
                ePrev[v] = u;
                ePrevConn[v] = road;
                ePrevCost[v] = cost;
                eHeap.push(nd, v);
            }
        }
    }
}

void PathFinder::runFrom(int src) {
    if (environment == 0) {
        return;
    }
    resetEnvSearch();
    if (src < 1 || src >= envNodes) {
        return;
    }
    eDist[src] = 0;
    eHeap.push(0, src);
    spreadEnv();
}

// Starts from every working charging station at once.
void PathFinder::runFromWorkingChargers() {
    if (environment == 0) {
        return;
    }
    resetEnvSearch();
    for (int id = 1; id < envNodes; id++) {
        if (environment->isChargingStation(id) && environment->isStationWorking(id)) {
            eDist[id] = 0;
            eHeap.push(0, id);
        }
    }
    spreadEnv();
}

// Nearest working charging station from the last run. Returns -1 if none is reachable.
int PathFinder::findNearestCharger() const {
    if (environment == 0) {
        return -1;
    }
    int best = -1;
    for (int id = 1; id < envNodes; id++) {
        if (eDist[id] >= distinf) {
            continue;
        }
        if (!environment->isChargingStation(id) || !environment->isStationWorking(id)) {
            continue;
        }
        if (best == -1 || eDist[id] < eDist[best]) {
            best = id;
        }
    }
    return best;
}

// Fills the stack with the route from the last run's source to dst.
// The top of the stack is the first location to move to. Returns the number of roads, or -1.
int PathFinder::buildPath(int dst, PathStack& stack) {
    stack.stackClean();
    if (environment == 0 || dst < 1 || dst >= envNodes || eDist[dst] >= distinf) {
        return -1;
    }

    int hops = 0;
    for (int v = dst; ePrev[v] != -1; v = ePrev[v]) {
        stack.stackInsert(v, ePrevConn[v], ePrevCost[v]);
        hops++;
    }
    return hops;
}