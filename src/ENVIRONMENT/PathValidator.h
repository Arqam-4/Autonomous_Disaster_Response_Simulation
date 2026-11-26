#pragma once

#include "MapTypes.h"
#include "Graph.h"

class PathValidator {
private:
	Graph* graph;

	int cheapestOpenEdge(int a, int b) const;

public:
	PathValidator();
	~PathValidator();

	void init(Graph* g);
	int computePathCost(const int* path, int length) const;
	bool isPathValid(const int* path, int length) const;
};
