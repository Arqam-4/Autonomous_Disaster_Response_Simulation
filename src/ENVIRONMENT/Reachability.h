#pragma once

#include "MapTypes.h"
#include "Graph.h"

// BFS 

class Reachability {
private:
	Graph* graph;  
	int numNodes;
	int* queue;
	bool* visited;

public:
	Reachability();
	~Reachability();

	void clear();
	bool init(Graph* g);
	bool isReachable(int src, int dst);
};