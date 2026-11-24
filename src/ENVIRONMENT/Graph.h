#pragma once

#include"MapTypes.h"

// Undirected Graphs (weighted) in arrays
// works with indexes

class Graph {
private:
	int numNodes;
	int numEdges;
	int nextfreeEntry;

public:

	//Adjacency list

	int* head;
	int* nextEntry;
	int* entryTo;
	int* entryConn;

	//One sloting

	int* edgeFrom;
	int* edgeTo;
	int* edgeCost;
	bool* roadOpen;

	Graph(const Graph&);
	Graph& operator = (const Graph&);

	Graph();
	~Graph();

	bool init(int nodes, int edges);
	void clear();

	bool addEdge(int edgeIndex, int from, int to,int cost, bool isOpen);
	int getNumNodes() const;
	int getNumEdges() const;

	int getFirstEntry(int node) const;
	int getNextEntry(int entry) const;
	int getEntryTo(int entry) const;
	int getEntryConn(int entry) const;

	int getEdgeFrom(int edge) const;
	int getEdgeTo(int edge) const;
	int getEdgeCost(int edge) const;
	bool isEdgeOpen(int edge) const;

	void setEdgeOpen(int edge, bool isOpen);

	bool isValidNode(int node) const;
	bool isValidEdge(int edge) const;
};

