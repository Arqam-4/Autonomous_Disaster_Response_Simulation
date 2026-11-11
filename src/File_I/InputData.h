#pragma once

#include"parameterData_I.h"
#include"LocationData_I.h"
#include"ConnectionData_I.h"
#include"RobotData_I.h"

#include<iostream>

class InputData {
	// Parameters
	ParameterData PARAM;
	// Location
	LocationData LOC;
	// ConnectionGraph & Status
	ConnectionData CONNECTIONS;
	// Robot Data arr
	RobotData ROBOTS;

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
			check = CONNECTIONS.Load(filePath, LOC);

		// ready the ROBOT Arr
		if (check)
			check = ROBOTS.Load(filePath, LOC);

	}


	//getters, ret the actual val not the copy so that the dest not destroys the orignal also
	ParameterData& getPARAM() {
		return PARAM;
	}

	LocationData& getLOC() {
		return LOC;
	}

	ConnectionData& getCONNECTIONS() {
		return CONNECTIONS;
	}

};