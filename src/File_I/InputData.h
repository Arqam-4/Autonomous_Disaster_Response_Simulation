#pragma once

#include"parameterData_I.h"
#include"LocationData_I.h"
#include"ConnectionData_I.h"
#include"RobotData_I.h"
#include"EventData_I.h"
#include"requestsData_I.h"

#include<iostream>

class InputData {
	// Parameters
	ParameterData PARAM;
	// Location
	LocationData LOC;
	// ConnectionGraph & Status
	ConnectionData CONN;
	// Robot Data arr
	RobotData ROB;
	// Events sorted array
	EventData EV;
	// Requests Array
	RequestData REQ;

public:

	// Flag to set if all loading successfully occured
	bool check;

	// constructor for data reading
	InputData(std::string filePath): check(1) {

		// add ifs after wards so check not gets overridden

		// ready the PARAMS
		check = PARAM.Load(filePath);

		// ready teh location
		if(check)
			check = LOC.LOAD(filePath);

		// ready the Connections Graph and Status, LOC is being passed as it is used to verify that conncection data has valid locations.
		if (check)
			check = CONN.Load(filePath, LOC);

		// ready the ROBOT Arr
		if (check)
			check = ROB.Load(filePath, LOC);

		// ready the REQUESTS Arr
		if (check)
			check = REQ.Load(filePath, LOC);

		// ready the ROBOT Arr
		if (check)
			check = EV.Load(filePath, LOC, CONN, ROB, REQ);

		// LOADING DID
	}


	//getters, ret the actual val not the copy so that the dest not destroys the orignal also
	ParameterData& getPARAM() {
		return PARAM;
	}

	LocationData& getLOC() {
		return LOC;
	}

	ConnectionData& getCONNECTIONS() {
		return CONN;
	}

	EventData& getEVENTS() {
		return EV;
	}

	RobotData& getROBOTS() {
		return ROB;
	}

	RequestData& getREQUESTS() {
		return REQ;
	}

};