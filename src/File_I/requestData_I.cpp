#include"requestsData_I.h"

#include<fstream>

using namespace std;

// RequestBlock getters
int RequestBlock::getId() const { return id; }
int RequestBlock::getReportTime() const { return reportTime; }
int RequestBlock::getLocation() const { return location; }
string RequestBlock::getCategory() const { return category; }
int RequestBlock::getUrgency() const { return urgency; }
int RequestBlock::getDuration() const { return duration; }
string RequestBlock::getState() const { return state; }
int RequestBlock::getAssignedRobot() const { return assignedRobot; }

// RequestBlock setters
void RequestBlock::setState(string newState) { state = newState; }
void RequestBlock::setAssignedRobot(int robotId) { assignedRobot = robotId; }

void RequestBlock::setUrgency(int newUrgency) {
	// urgency must stay in 1 to 5
	if (newUrgency < 1 || newUrgency > 5) {
		cout << "Bad Urgency level, not changed" << endl;
		return;
	}
	// if normal urgency level
	urgency = newUrgency;
}


// ARR GETTERS
RequestBlock*& RequestData::getRequestData() {
	return arr;
}

int RequestData::getRequestCount() {
	return requestCapacity;
}


// LOAD FUNCTION
// after eac read use .fail() to verify if any read fails, if yes ret 0
bool RequestData::Load(string filePath, LocationData& LOC) {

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

	// loop that will read till we get Requests
	while (Ifile >> temp1) {

		// skip comments
		if (temp1[0] == '#') {
			Ifile.ignore(1000, '\n');
			continue;
		}

		// bypass data till we reach REQUESTS
		if (temp1 == "REQUESTS") {
			break;
		}

		// if no REQUESTS Sector found
		if (Ifile.eof() || temp1 == "EVENTS") {
			return 0;
		}

	}

	// now marker is just behind the number of requests
	// read the value in int format directly
	Ifile >> requestCapacity;

	// count in header must be a number above 0
	if (Ifile.fail() || requestCapacity <= 0) {
		cout << "Invalid info for request count" << endl;
		return 0;
	}

	// ids start from 1 so one extra slot is kept, slot 0 is not used
	//
	// ALLOCATING DYNAMICALLY the system
	//
	arr = new RequestBlock[requestCapacity + 1];

	string tempIdStr;
	int tempId;
	int tempReportTime;
	int tempLoc;
	string tempCategory;
	int tempUrgency;
	int tempDuration;

	// local counter of the records really read
	int count = 0;

	// we will exit loop the moment we will hit next section
	while (1) {

		// first word is read in str so the next section name can be caught, we will later conv it to int
		Ifile >> tempIdStr;

		if (Ifile.fail()) {
			cout << "Error in reading Request data" << endl;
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
		if (tempIdStr == "EVENTS") {
			// compare the count in file with the records counted, they must be exactly equal if sector ended
			if (count != requestCapacity) {
				cout << "Invalid info for request count" << endl;
				return 0;
			}
			return 1;
		}

		// request id read, convert the str to int and reject non digit chars
		tempId = 0;
		int tempInt = 0;

		for (int i = 0; tempIdStr[i] != '\0'; i++) {
			if (tempIdStr[i] < '0' || tempIdStr[i] > '9') {
				cout << "Invalid request id" << endl;
				return 0;
			}
			// conv to dec from assci
			tempInt = tempIdStr[i] - '0';
			// add to right of number
			tempId = (tempId * 10) + tempInt;
		}

		Ifile >> tempReportTime;
		Ifile >> tempLoc;
		Ifile >> tempCategory;
		Ifile >> tempUrgency;
		Ifile >> tempDuration;

		// any of the six reads failed
		if (Ifile.fail()) {
			cout << "Invalid request record" << endl;
			return 0;
		}

		// more records than the count in file, stop before writing outside the array
		count++;
		// adding check inside so no outofbond arr writing occurs in our code
		if (count > requestCapacity) {
			cout << "Invalid info for request count" << endl;
			return 0;
		}

		// id must be from 1 to the count, and each id can be used only once
		if (tempId < 1 || tempId > requestCapacity) {
			cout << "Request id is out of range" << endl;
			return 0;
		}
		if (arr[tempId].getId() != 0) {
			cout << "Request id is repeated" << endl;
			return 0;
		}

		// check if request loc exisits
		if (tempLoc <= 0 || tempLoc > LOC.getCount()) {
			cout << "Request has a location that does not exist" << endl;
			return 0;
		}

		// category must be one of the four valid values
		if (tempCategory != "MEDICAL" && tempCategory != "FIRE" && tempCategory != "SUPPLY" && tempCategory != "SEARCH") {
			cout << "Invalid request category" << endl;
			return 0;
		}

		// urgency must be from 1 to 5
		if (tempUrgency < 1 || tempUrgency > 5) {
			cout << "Invalid request urgency" << endl;
			return 0;
		}

		// duration must be above 0
		if (tempDuration <= 0) {
			cout << "Request duration must be greater than 0" << endl;
			return 0;
		}

		// storing the request at its id index
		arr[tempId] = RequestBlock(tempId, tempReportTime, tempLoc, tempCategory, tempUrgency, tempDuration);

	}
	return 1;
}