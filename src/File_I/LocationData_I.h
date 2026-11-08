#pragma once

#include<iostream>

using namespace std;

class LocationData {
private:
	int locId;
	string locName;
	string locType;

	LocationData* arr;
	int count;
public:

	LocationData::LocationData() : locId(-1), locName(""), locType(""), arr(nullptr), count(0) {}

	LocationData::~LocationData() {
		delete[] arr;
	}



	int getLocId() const;
	string getLocName() const;
	string getLocType() const;

	void setLocId(int id);
	void setLocName(string name);
	void setLocType(string type);

	LocationData* getArr() const;
	int getCount() const;

	bool LOAD(string filePath);
};


