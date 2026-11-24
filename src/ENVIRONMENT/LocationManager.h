#pragma once

#include"MapTypes.h"

//Location information and converts ids to indexes of arrays

class LocationManager {
private:
	int count;
	int maxlocid;
	int* idtoindex;
	int* id[];
	char* names;
	int* types;

public:

	LocationManager();
	~LocationManager();

	void clear();
	bool build(const Maplocation* locs, int n);

	int getCount() const;
	bool isValidLocation(int id) const;
	int getIndex(int id) const;
	int getIdAt(int index) const;
	const char* getName(int id) const;
	int getType(int id) const;
	const char* getTypeName(int id) const;
	bool isChargingStation(int id) const;
	int getTypeAtIndex(int index) const;
};
};