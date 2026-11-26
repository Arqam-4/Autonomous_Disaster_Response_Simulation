#include "PathValidator.h"

PathValidator::PathValidator() {
	graph = 0;
}
PathValidator::~PathValidator() {}

void PathValidator::init(Graph* g) {
	graph = g;
}

// cheapest open road between two nodes, or -1 (invlaid) if there is none

int PathValidator::cheapestOpenEdge(int a, int b) const {
	int best = -1;
	for (int e = graph->getFirstEntry(a); e != -1; e = graph->getNextEntry(e)) {
		if (graph->getEntryTo(e) != b) continue;
		int c = graph->getEntryConn(e);
		if (!graph->isEdgeOpen(c)) continue;
		if (best == -1 || graph->getEdgeCost(c) < graph->getEdgeCost(best))
			best = c;
	}
	return best;
}

// total cost of the route, -1 for missing, blocked or invalidy

int PathValidator::computePathCost(const int* path, int length) const {
	if (graph == 0 || path == 0 || length <= 0) return -1;
	if (!graph->isValidNode(path[0])) return -1;

	int total = 0;
	for (int i = 1; i < length; i++) {
		if (!graph->isValidNode(path[i])) return -1;
		int edge = cheapestOpenEdge(path[i - 1], path[i]);
		if (edge == -1) return -1;
		total += graph->getEdgeCost(edge);
	}
	return total;
}

bool PathValidator::isPathValid(const int* path, int length) const {
	return computePathCost(path, length) >= 0;
}
