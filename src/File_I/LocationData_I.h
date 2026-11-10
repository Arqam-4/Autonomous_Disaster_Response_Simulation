#pragma once

#include<iostream>

using namespace std;

class LocationBlock {
	int locId;
	string locName;
	string locType;

public:
		LocationBlock() : locId(-1), locName(""), locType("") {}

		friend class LocationData;
};

class LocationData {
private:

	LocationBlock* arr;
	int count;
public:

	LocationData() : arr(nullptr), count(0) {}

	~LocationData() {
		delete[] arr;
	}

	LocationBlock* getArr() const;
	int getCount() const;

	int getLocId(int index) const;
	string getLocName(int index) const;
	string getLocType(int index) const;

	void setLocId(int index ,int id);
	void setLocName(int index, string name);
	void setLocType(int index, string type);

	bool LOAD(string filePath);
};