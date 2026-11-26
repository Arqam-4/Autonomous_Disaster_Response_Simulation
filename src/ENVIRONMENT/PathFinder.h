#pragma once

#include "MapTypes.h"
#include "Graph.h"
#include "MinHeap.h"
#include "Environment.h"
#include "DS/PathStack.h"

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

	Environment* environment;
	int envNodes;
	int* eDist;
	int* ePrev;
	int* ePrevConn;
	int* ePrevCost;
	bool* eDone;
	MinHeap eHeap;

	void resetEnvSearch();
	void spreadEnv();

public:

	PathFinder();
	PathFinder(Environment& env);
	~PathFinder();

	void clear();
	bool init(Graph* g);

	void runDijkstra(int src, int dst);
	bool findShortestPath(int src, int dst, int* pathOut, int maxSize,
		int& pathLength, int& totalCost);
	int getDistance(int node) const;

    void runFrom(int src);
    void runFromWorkingChargers();
    bool canReach(int node) const;
    int findNearestCharger() const;
    int buildPath(int dst, PathStack& stack);
};