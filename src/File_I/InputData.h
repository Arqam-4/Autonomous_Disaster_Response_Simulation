#pragma once

#include"parameterData_I.h"
#include"LocationData_I.h"
#include<iostream>

class InputData {
	// Parameters
	ParameterData PARAM;
	// Location
	LocationData LOC;

public:

	// Flag to set if all loading successfully occured
	bool check;

	// constructor for data reading
	InputData(std::string filePath): check(1) {
		// ready the PARAMS
		check = PARAM.Load(filePath);
		// ready teh location
		check = LOC.LOAD(filePath);

	}

	ParameterData getPARAM() {
		retrun PARAM;
	}

	LocationData getLOC() {
		return LOC;
	}

};