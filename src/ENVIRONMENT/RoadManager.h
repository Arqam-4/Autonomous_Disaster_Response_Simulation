#pragma once

#include "MapTypes.h"
#include "Graph.h"
#include "LocationManager.h"

// Manages roads using scenario IDs on top of the Graph.
class RoadManager {
private:
	Graph* graph;                 
	LocationManager* locations;  
	int count;
	int maxConnId;
	int* idToIndex;               
	int* ids;                    


public:
	RoadManager();
	~RoadManager();

	//Build the graph from locations and roads ie edges and vertices
	void clear();

	bool build(Graph* g, LocationManager* l, const MapConnectioninput* conns, int n);

	int getCount() const;
	bool isValidConnection(int connId) const;
	int getIndex(int connId) const;
	int getIdAt(int edgeIndex) const;

	int getFrom(int connId) const;
	int getTo(int connId) const;
	int getCost(int connId) const;
	bool isOpen(int connId) const;

	int roadExists(int locA, int locB, bool onlyOpen) const;
	int getNeighbours(int locId, int* out, int maxSize, bool onlyOpen) const;

	int countOpen() const;
	int countBlocked() const;

	int blockRoad(int connId);
	int unblockRoad(int connId);
};