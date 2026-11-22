#include"RobotData_I.h"
#include<fstream>

using namespace std;

// RobotBlock getters
int RobotBlock::getId() const { return id; }
int RobotBlock::getStartLocation() const { return startLocation; }
int RobotBlock::getCurrentLocation() const { return currentLocation; }
string RobotBlock::getCapability() const { return capability; }
string RobotBlock::getState() const { return state; }
int RobotBlock::getCurrentBattery() const { return currentBattery; }
int RobotBlock::getMaxBattery() const { return maxBattery; }
int RobotBlock::getInitialBattery() const { return initialBattery; }
int RobotBlock::getAssignedRequest() const { return assignedRequest; }

// RobotBlock setters
void RobotBlock::setCurrentLocation(int location) { currentLocation = location; }
void RobotBlock::setState(string newState) { state = newState; }
void RobotBlock::setAssignedRequest(int requestId) { assignedRequest = requestId; }

void RobotBlock::setCurrentBattery(int battery) {
	// battery can not go below 0 or above max
	if (battery < 0) {
		cout << "Bad Battery level, below 0, is now set to 0" << endl;
		battery = 0;
	}
	if (battery > maxBattery){
		cout << "Bad Battery level, above max, is now set to max" << endl;
		battery = maxBattery;
	}
	// if normal bat level
	currentBattery = battery;
}

RobotBlock* &RobotData::getRobotData() {
	return arr;
}

int RobotData::getRobotCount() {
	return robotCapacity;
}

// after eac read use .fail() to verify if any read fails, if yes ret 0
bool RobotData::Load(string filePath, LocationData& LOC) {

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

	// loop that will read till we get Robots
	while (Ifile >> temp1) {

		// skip comments
		if (temp1[0] == '#') {
			Ifile.ignore(1000, '\n');
			continue;
		}

		// bypass data till we reach ROBOTS
		if (temp1 == "ROBOTS") {
			break;
		}

		// if no ROBOTS Sector found
		if (Ifile.eof() || temp1 == "REQUESTS") {
			return 0;
		}

	}

	// now marker is just behind the number of robots
	// read the value in int format directly
	Ifile >> robotCapacity;

	// count in header must be a number above 0
	if (Ifile.fail() || robotCapacity <= 0) {
		cout << "Invalid info for robot count" << endl;
		return 0;
	}

	// ids start from 1 so one extra slot is kept, slot 0 is not used
	//
	// ALLOCATING DYNAMICALLY the system
	//
	arr = new RobotBlock[robotCapacity + 1];

	string tempIdStr;
	int tempId;
	int tempStartLoc;
	string tempCapability;
	int tempMaxBattery;
	int tempInitBattery;

	// local counter of the records really read
	int count = 0;
	// id of the prev record
	int oldId = 0;

	// we will exit loop the moment we will hit next section
	while (1) {

		// first word is read in str so the next section name can be caught, we will later conv it to int
		Ifile >> tempIdStr;

		if (Ifile.fail()) {
			cout << "Error in reading Robot data" << endl;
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
		if (tempIdStr == "REQUESTS") {
			// compare the count in file with the records counted, they must be exactly equal if sector ended
			if (count != robotCapacity) {
				cout << "Invalid info for robot count" << endl;
				return 0;
			}
			return 1;
		}

		// robot id read, convert the str to int and reject non digit chars
		tempId = 0;
		int tempInt = 0;

		for (int i = 0; tempIdStr[i] != '\0'; i++) {
			if (tempIdStr[i] < '0' || tempIdStr[i] > '9') {
				cout << "Invalid robot id" << endl;
				return 0;
			}
			// conv to dec from assci
			tempInt = tempIdStr[i] - '0';
			// add to right of number
			tempId = (tempId * 10) + tempInt;
		}

		Ifile >> tempStartLoc;
		Ifile >> tempCapability;
		Ifile >> tempMaxBattery;
		Ifile >> tempInitBattery;

		// any of the five reads failed
		if (Ifile.fail()) {
			cout << "Invalid robot record" << endl;
			return 0;
		}

		// more records than the count in file, stop before writing outside the array
		count++;
		// adding check inside so no outofbond arr writing occurs in our code
		if (count > robotCapacity) {
			cout << "Invalid info for robot count" << endl;
			return 0;
		}

		// check that the id is +1 of the prev id, use a oldid var to store prev id
		if (tempId != oldId + 1) {
			cout << "Robot ids are not continuous" << endl;
			return 0;
		}
		oldId = tempId;

		// check if start loc exisits
		if (tempStartLoc <= 0 || tempStartLoc > LOC.getCount()) {
			cout << "Robot has a start location that does not exist" << endl;
			return 0;
		}

		// capability must be one of the five valid values
		if (tempCapability != "MEDICAL" && tempCapability != "FIRE" && tempCapability != "SUPPLY"
			&& tempCapability != "SEARCH" && tempCapability != "GENERAL") {
			cout << "Invalid robot capability" << endl;
			return 0;
		}

		// max battery must be above 0
		if (tempMaxBattery <= 0) {
			cout << "Robot max battery must be greater than 0" << endl;
			return 0;
		}

		// initial battery can not be negative or above the max
		if (tempInitBattery < 0 || tempInitBattery > tempMaxBattery) {
			cout << "Invalid robot initial battery" << endl;
			return 0;
		}

		// storing the robot at its id index
		arr[tempId] = RobotBlock(tempId, tempStartLoc, tempCapability, tempMaxBattery, tempInitBattery, LOC.getCount());

	}
	return 1;
}