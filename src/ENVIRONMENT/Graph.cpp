#include "Graph.h"

Graph::Graph() {
	numNodes = 0;
	numEdges = 0;
	nextfreeEntry = 0;
	head = 0;
	nextEntry = 0;
	entryTo = 0;
	entryConn = 0;
	edgeFrom = 0;
	edgeTo = 0;
	edgeCost = 0;
	roadOpen = 0;

}

Graph::~Graph() {
	clear();
}

// frees every array and resets the graph to its empty state
void Graph::clear() {
	delete[] head;
	delete[] nextEntry;
	delete[] entryTo;
	delete[] entryConn;
	delete[] edgeFrom;
	delete[] edgeTo;
	delete[] edgeCost;
	delete[] roadOpen;

	head = 0;
	nextEntry = 0;
	entryTo = 0;
	entryConn = 0;
	edgeFrom = 0;
	edgeTo = 0;
	edgeCost = 0;
	roadOpen = 0;

	numNodes = 0;
	numEdges = 0;
	nextFreeEntry = 0;

}

// allocates memory for the given number of nodes and edges
bool Graph::init(int nodes, int edges) {
	clear();

	if (nodes <= 0 || edges < 0)
		return false;

	numNodes = nodes;
	numEdges = edges;
	nextFreeEntry = 0;

	// at least size 1 so new[] never gets size 0
	int edgeSlots = edges > 0 ? edges : 1;
	int entrySlots = edges > 0 ? 2 * edges : 1;

	head = new int[numNodes];
	nextEntry = new int[entrySlots];
	entryTo = new int[entrySlots];
	entryConn = new int[entrySlots];
	edgeFrom = new int[edgeSlots];
	edgeTo = new int[edgeSlots];
	edgeCost = new int[edgeSlots];
	roadOpen = new bool[edgeSlots];

	for (int i = 0; i < numNodes; i++)
		head[i] = -1;

	for (int i = 0; i < entrySlots; i++) {
		nextEntry[i] = -1;
		entryTo[i] = -1;
		entryConn[i] = -1;
	}

	for (int i = 0; i < edgeSlots; i++) {
		edgeFrom[i] = -1;
		edgeTo[i] = -1;
		edgeCost[i] = 0;
		roadOpen[i] = false;
	}

	return true;
}

// stores one road and adds it to the adjacency lists in both directions
bool Graph::addEdge(int edgeIndex, int from, int to, int cost, bool isOpen) {
	if (!isValidEdge(edgeIndex) || !isValidNode(from) || !isValidNode(to))
		return false;
	if (!isValidCost(cost))
		return false;
	if (nextFreeEntry + 2 > 2 * numEdges)
		return false;

	edgeFrom[edgeIndex] = from;
	edgeTo[edgeIndex] = to;
	edgeCost[edgeIndex] = cost;
	roadOpen[edgeIndex] = isOpen;

	// entry for from -> to
	int e1 = nextFreeEntry++;
	entryTo[e1] = to;
	entryConn[e1] = edgeIndex;
	nextEntry[e1] = head[from];
	head[from] = e1;

	// entry for to -> from
	int e2 = nextFreeEntry++;
	entryTo[e2] = from;
	entryConn[e2] = edgeIndex;
	nextEntry[e2] = head[to];
	head[to] = e2;

	return true;
}

int Graph::getNumNodes() const { return numNodes; }
int Graph::getNumEdges() const { return numEdges; }

bool Graph::isValidNode(int node) const {
	return node >= 0 && node < numNodes;
}

bool Graph::isValidEdge(int edge) const {
	return edge >= 0 && edge < numEdges;
}

int Graph::getFirstEntry(int node) const {
	if (!isValidNode(node)) return -1;
	return head[node];
}

int Graph::getNextEntry(int entry) const {
	if (entry < 0 || entry >= nextFreeEntry) return -1;
	return nextEntry[entry];
}

int Graph::getEntryTo(int entry) const {
	if (entry < 0 || entry >= nextFreeEntry) return -1;
	return entryTo[entry];
}

int Graph::getEntryConn(int entry) const {
	if (entry < 0 || entry >= nextFreeEntry) return -1;
	return entryConn[entry];
}

int Graph::getEdgeFrom(int edge) const {
	if (!isValidEdge(edge)) return -1;
	return edgeFrom[edge];
}

int Graph::getEdgeTo(int edge) const {
	if (!isValidEdge(edge)) return -1;
	return edgeTo[edge];
}

int Graph::getEdgeCost(int edge) const {
	if (!isValidEdge(edge)) return -1;
	return edgeCost[edge];
}

bool Graph::isEdgeOpen(int edge) const {
	if (!isValidEdge(edge)) return false;
	return roadOpen[edge];
}

void Graph::setEdgeOpen(int edge, bool isOpen) {
	if (!isValidEdge(edge)) return;
	roadOpen[edge] = isOpen;
}