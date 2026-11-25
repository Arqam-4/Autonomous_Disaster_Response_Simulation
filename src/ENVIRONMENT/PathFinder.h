#pragma once

#include "MapTypes.h"
#include "Graph.h"
#include "MinHeap.h"

//Dijikstra's find shortest path
// do with node indexes

class PathFinder {
private:
	Graph* graph;
	int numNodes;
	int* dist;
	int* prev;
	bool* done;
	MinHeap heap;

public:

	PathFinder();
	~PathFinder();

	void clear();
	bool init(Graph* g);

	void runDijkstra(int src, int dst);
	bool findShortestPath(int src, int dst, int* pathOut, int maxSize,
		int& pathLength, int& totalCost);
	int getDistance(int node) const;
};

