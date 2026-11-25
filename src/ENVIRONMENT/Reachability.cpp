#include "Reachability.h"

// Checks for possible route from source to dest using bfs, ignore blocked roads

Reachability::Reachability() {
	graph = 0;
	numNodes = 0;
	queue = 0;
	visited = 0;
}

Reachability::~Reachability() {
	clear();
}

void Reachability::clear() {
	delete[] queue;
	delete[] visited;
	queue = 0;
	visited = 0;
	graph = 0;
	numNodes = 0;
}

//Init initializes the graph for reachability

bool Reachability::init(Graph* g) {
	clear();
	if (g == 0 || g->getNumNodes() <= 0)
		return false;
	graph = g;
	numNodes = g->getNumNodes();
	queue = new int[numNodes];
	visited = new bool[numNodes];
	return true;
}

// Checks for possible road not considering cost

bool Reachability::isReachable(int src, int dst) {
	if (graph == 0) return false;
	if (!graph->isValidNode(src) || !graph->isValidNode(dst)) return false;
	if (src == dst) return true;

	for (int i = 0; i < numNodes; i++)
		visited[i] = false;

	int front = 0, back = 0;
	queue[back++] = src;
	visited[src] = true;

	while (front < back) {
		int u = queue[front++];
		for (int e = graph->getFirstEntry(u); e != -1; e = graph->getNextEntry(e)) {
			if (!graph->isEdgeOpen(graph->getEntryConn(e))) continue;   // blocked
			int v = graph->getEntryTo(e);
			if (v == dst) return true;
			if (!visited[v]) {
				visited[v] = true;
				queue[back++] = v;
			}
		}
	}
	return false;
}