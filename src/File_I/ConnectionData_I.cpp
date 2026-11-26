#include"ConnectionData_I.h"
#include<fstream>

using namespace std;

bool ConnectionData::getConnectionStatus(int index) {
	return ConnectionStatus[index];
}

void ConnectionData::setConnectionStatus(int index, bool isOpen) {
	ConnectionStatus[index] = isOpen;
}

ConnectionList& ConnectionData::getList(int locationId) {
	return ConnectionGraph[locationId];
}

int ConnectionData::getConnectionCapacity() {
	return connectionCapacity;
}

int ConnectionData::getGraphNodeCount() {
	return graphNodeCount;
}

// after eac read use .fail() to verify if any read fails, if yes ret 0
bool ConnectionData::Load(string filePath, LocationData& LOC) {


	// creating file obj
	ifstream Ifile;

	// opeing the serario file
	Ifile.open(filePath);

	//Error ret if file not opened
	if (!Ifile.is_open()) {
		cout << "File doesn't Exsists" << endl;
		return 0;
	}

	// reading the file
	string temp1;

	// file start from the PARAM section so ne need to reach there
	// loop that will read till we get LOCATIONS
	while (Ifile >> temp1) {

		// skip comments
		if (temp1[0] == '#') {
			Ifile.ignore(1000, '\n');
			continue;
		}

		// bypass data till we reach CONNECTIONS
		if (temp1 == "CONNECTIONS") {
			break;
		}

		// if no CONNECTIONS Sector found
		if (Ifile.eof() || temp1 == "ROBOTS") {
			return 0;
		}

	}

	// now marker is just behind the number of connections
	// read the value in int format directly
	Ifile >> connectionCapacity;

	// count in header must be a number above 0
	if (Ifile.fail() || connectionCapacity <= 0) {
		cout << "Invalid info for conn count" << endl;
		return 0;
	}

	// ids start from 1 so one extra slot is kept, slot 0 is not used
	// 
	// ALLOCATING DYNAMICALLY the system
	//
	graphNodeCount = LOC.getCount() + 1;
	ConnectionGraph = new ConnectionList[graphNodeCount];
	ConnectionStatus = new bool[connectionCapacity + 1];

	string tempIdStr;
	int tempId;
	int tempLocA;
	int tempLocB;
	int tempCost;
	string tempStatus;

	// local counter of the records really read
	int count = 0;
	// id of the prev record
	int oldId = 0;

	// we will exit loop the moment we will hit next section
	while (1) {

		// for each line read the first three in int format and build the adj list, for 4th read in str and make teh status arr

		// first word is read in str so the next section name can be caught, we will later conv it to int
		Ifile >> tempIdStr;

		if (Ifile.fail()) {
			cout << "Error in reading Connection data" << endl;
			return 0;
		}

		// skip comment lines
		if (tempIdStr[0] == '#') {
			//ignore the line till the endl
			Ifile.ignore(1000, '\n');
			// go for next line
			continue;
		}

		// here check that if the the next line has the next section starting if yep then ret 1
		if (tempIdStr == "ROBOTS") {
			// compare the count in file with the records counted
			if (count != connectionCapacity) {
				cout << "Invalid info for conn count" << endl;
				return 0;
			}
			return 1;
		}

		// connection id read, convert the str to int and reject non digit chars
		tempId = 0;
		int tempInt = 0;

		for (int i = 0; tempIdStr[i] != '\0'; i++) {
			if (tempIdStr[i] < '0' || tempIdStr[i] > '9') {
				cout << "Invalid connection id" << endl;
				return 0;
			}
			// conv to dec from assci
			tempInt = tempIdStr[i] - '0';
			// add to right of number
			tempId = (tempId * 10) + tempInt;
		}

		Ifile >> tempLocA;
		Ifile >> tempLocB;
		Ifile >> tempCost;
		Ifile >> tempStatus;

		// any of the four reads failed
		if (Ifile.fail()) {
			cout << "Invalid connection record" << endl;
			return 0;
		}

		// more records than the count in file, stop before writing outside the arrays
		count++;
		// adding check inside so no outofbond arr writing occurs in our code
		if (count > connectionCapacity) {
			cout << "Invalid info for conn count" << endl;
			return 0;
		}

		// check that the id is +1 of the prev id, use a oldid var to store prev id
		if (tempId != oldId + 1) {
			cout << "Connection ids are not continuous" << endl;
			return 0;
		}
		oldId = tempId;

		// check if locA and locB exisits;
		//if locA is smaller than LOC.getCount()  and greater then 0, it is a correct loc same for lc B so imp thsi logic
		if (tempLocA <= 0 || tempLocA > LOC.getCount() || tempLocB <= 0 || tempLocB > LOC.getCount()) {
			cout << "Connection has a location that does not exist" << endl;
			return 0;
		}

		// cost must be above 0
		if (tempCost <= 0) {
			cout << "Connection cost must be greater than 0" << endl;
			return 0;
		}

		// 
		//  ADAJENCY LIST MANAGEMENT
		// 
		// if loc are inv ret0 if not now we will do 
		ConnectionGraph[tempLocA].addNeighbour(tempLocB, tempId, tempCost);
		
		ConnectionGraph[tempLocB].addNeighbour(tempLocA, tempId, tempCost);
		
		if (tempStatus == "OPEN")
			ConnectionStatus[tempId] = 1;
		else if (tempStatus == "BLOCKED")
			ConnectionStatus[tempId] = 0;

		// as invlaid val was presnet.
		else {
			cout << "Invalid connection status" << endl;
			return 0;
		}

	}
	return 1;
}