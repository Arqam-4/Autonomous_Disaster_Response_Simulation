#include "PathFinder.h"

PathFinder::PathFinder() {
	graph = 0;
	numNodes = 0;
	dist = 0;
	prev = 0;
	done = 0;
}

PathFinder::~PathFinder() {
	clear();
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

int PathFinder::getDistance(int node) {
	if (dist == 0 || node < 0 || node >= numNodes) return distinf;
	return dist[node];
}
