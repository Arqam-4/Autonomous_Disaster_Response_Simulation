#pragma once

#include"parameterData_I.h"
#include<iostream>

class InputData {
	// Parameters
	ParameterData PARAM;
	

public:

	// Flag to set if all loading successfully occured
	bool check;

	InputData(std::string filePath): check(1) {
		// ready the PARAMS
		check = PARAM.Load(filePath);
	}
};