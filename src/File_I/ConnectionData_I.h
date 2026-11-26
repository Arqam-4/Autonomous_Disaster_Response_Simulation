#pragma once

#include"ConnectionList_I.h"
#include"LocationData_I.h"

#include <iostream>

using namespace std;

class ConnectionData {

	// GRAPH
	//array of lists of Connection Nodes
	ConnectionList* ConnectionGraph;

	int graphNodeCount;

	// Status Array
	// F-> Blocked, T- UBlock
	bool *ConnectionStatus;

	int connectionCapacity;

public:

	ConnectionData() : ConnectionGraph(nullptr), graphNodeCount(0), ConnectionStatus(nullptr), connectionCapacity(0) {}

	bool Load(string filePath, LocationData& LOC);

	bool getConnectionStatus(int index);
	void setConnectionStatus(int index, bool isOpen);
	ConnectionList& getList(int locationId);

	int getGraphNodeCount();

	int getConnectionCapacity();

	~ConnectionData() {
		delete[] ConnectionGraph;
		delete[] ConnectionStatus;
		ConnectionGraph = nullptr;
		ConnectionStatus = nullptr;
	}

};