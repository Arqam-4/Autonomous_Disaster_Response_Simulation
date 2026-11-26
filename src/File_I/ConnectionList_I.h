#pragma once

#include <iostream>

using namespace std;

// nodes in the connection lists

class ConnectionBlock{
	int neighbourId;
	int connectionId;
	float cost;
	ConnectionBlock* next;

public:

	ConnectionBlock() : neighbourId(0), connectionId(0), cost(0.0), next(nullptr) {}

	ConnectionBlock(int Nid, int Cid, float cost) : neighbourId(Nid), connectionId(Cid), cost(cost), next(nullptr) {}

	int getNeighbourId() const { return neighbourId; }
	int getConnectionId() const { return connectionId; }
	float getCost() const { return cost; }
	ConnectionBlock* getNext() const { return next; }

	friend class ConnectionList;

	friend class ConnectionData;
};


// singly linked list for Connection Grap imp by AdjList
// we will no limit on list size

class ConnectionList {

	ConnectionBlock* CL_head;

	int neighbourCount;

public:

	// constructor
	ConnectionList() : CL_head(nullptr), neighbourCount(0) {}


	// member functions
	void addNeighbour(int Nid, int Cid, float cost);

	int getNeignbourCount();
	ConnectionBlock* getHead() const { return CL_head; }

	// destructor
	~ConnectionList() {
		ConnectionBlock* current = CL_head;
		while (current != nullptr) {
			ConnectionBlock* nextBlock = current->next; 
			delete current;                             
			current = nextBlock;
		}
		CL_head = nullptr;
	}


	friend class ConnectionGraph;

};