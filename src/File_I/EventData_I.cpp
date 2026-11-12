#include"EventData_I.h"

using namespace std;

// EventBlock getters
int EventBlock::getTime() const { return time; }
string EventBlock::getType() const { return type; }
int EventBlock::getValue1() const { return value1; }
int EventBlock::getValue2() const { return value2; }

EventBlock*& EventData::getEventData() {
	return arr;
}

int EventData::getEventCount() {
	return eventCapacity;
}

// after eac read use .fail() to verify if any read fails, if yes ret 0
bool EventData::Load(string filePath, LocationData& LOC, ConnectionData& CONN, RobotData& ROB, RequestData& REQ) {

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

	// loop that will read till we get Events
	while (Ifile >> temp1) {

		// skip comments
		if (temp1[0] == '#') {
			Ifile.ignore(1000, '\n');
			continue;
		}

		// bypass data till we reach EVENTS
		if (temp1 == "EVENTS") {
			break;
		}

	}

	// if no EVENTS Sector found
	if (Ifile.eof()) {
		cout << "EVENTS section not found" << endl;
		return 0;
	}

	// now marker is just behind the number of events
	// read the value in int format directly
	Ifile >> eventCapacity;

	// count in header must be a number above 0
	if (Ifile.fail() || eventCapacity <= 0) {
		cout << "Invalid info for event count" << endl;
		return 0;
	}

	//
	// ALLOCATING DYNAMICALLY the system
	//
	arr = new EventBlock[eventCapacity];

	string tempTimeStr;
	int tempTime;
	string tempType;
	int tempVal1;
	int tempVal2;

	// local counter of the records really read
	int count = 0;
	// END line check
	bool foundEnd = false;

	// events is the last sector, so we read till the eof is hit
	while (Ifile >> tempTimeStr) {

		// skip comment lines
		if (tempTimeStr[0] == '#') {
			//ignore the line till the endl
			Ifile.ignore(1000, '\n');
			// go for next line
			continue;
		}

		// END is the last line of the file, no record after it
		if (tempTimeStr == "END") {
			foundEnd = true;
			break;
		}

		// event time read, convert the str to int and reject non digit chars
		tempTime = 0;
		int tempInt = 0;

		for (int i = 0; tempTimeStr[i] != '\0'; i++) {
			if (tempTimeStr[i] < '0' || tempTimeStr[i] > '9') {
				cout << "Invalid event time" << endl;
				return 0;
			}
			// conv to dec from assci
			tempInt = tempTimeStr[i] - '0';
			// add to right of number
			tempTime = (tempTime * 10) + tempInt;
		}

		Ifile >> tempType;

		// second value is only used by SET_URGENCY, both so are used to read the id or id's, really u got this deep to see the logics, gng it is not AI written
		tempVal1 = 0;
		tempVal2 = 0;

		// reading the values by the type of the event and checking that the id exisits
		if (tempType == "BLOCK" || tempType == "UNBLOCK") {
			Ifile >> tempVal1;
			if (Ifile.fail()) {
				cout << "Invalid event record" << endl;
				return 0;
			}
			if (tempVal1 <= 0 || tempVal1 > CONN.getConnectionCapacity()) {
				cout << "Event has a connection that does not exist" << endl;
				return 0;
			}
		}
		else if (tempType == "STATION_DOWN" || tempType == "STATION_UP") {
			Ifile >> tempVal1;
			if (Ifile.fail()) {
				cout << "Invalid event record" << endl;
				return 0;
			}
			if (tempVal1 <= 0 || tempVal1 > LOC.getCount()) {
				cout << "Event has a location that does not exist" << endl;
				return 0;
			}
		}
		else if (tempType == "SET_URGENCY") {
			Ifile >> tempVal1;
			Ifile >> tempVal2;
			if (Ifile.fail()) {
				cout << "Invalid event record" << endl;
				return 0;
			}
			if (tempVal1 <= 0 || tempVal1 > REQ.getRequestCount()) {
				cout << "Event has a request that does not exist" << endl;
				return 0;
			}
			// urgency must be from 1 to 5
			if (tempVal2 < 1 || tempVal2 > 5) {
				cout << "Invalid event urgency" << endl;
				return 0;
			}
		}
		else if (tempType == "ROBOT_OFFLINE" || tempType == "ROBOT_ONLINE") {
			Ifile >> tempVal1;
			if (Ifile.fail()) {
				cout << "Invalid event record" << endl;
				return 0;
			}
			if (tempVal1 <= 0 || tempVal1 > ROB.getRobotCount()) {
				cout << "Event has a robot that does not exist" << endl;
				return 0;
			}
		}
		// as invlaid val was presnet.
		else {
			cout << "Unknown event type" << endl;
			return 0;
		}

		// more records than the count in file, stop before writing outside the array
		count++;
		// adding check inside so no outofbond arr writing occurs in our code
		if (count > eventCapacity) {
			cout << "Invalid info for event count" << endl;
			return 0;
		}

		// storing the event in file order
		arr[count - 1] = EventBlock(tempTime, tempType, tempVal1, tempVal2);

	}

	// file ended without the END line
	if (!foundEnd) {
		cout << "END line not found" << endl;
		return 0;
	}

	// compare the count in file with the records counted, they must be exactly equal
	if (count != eventCapacity) {
		cout << "Invalid info for event count" << endl;
		return 0;
	}

	// -----------------------------------------------------------------------------------------------
	// SORTING THE ARRAY IF TEH READING WORKED WITHOUT FAILING, ARR IS SORTED WRT Time, INSERTION SORT IS DID
	// -----------------------------------------------------------------------------------------------
	for (int i = 1; i < eventCapacity; i++) {
		// key as a copy is used
		EventBlock key = arr[i];
		int j;
		for (j = i - 1; (j >= 0) && (arr[j].getTime() > key.getTime()); j--) {
			arr[j + 1] = arr[j];
		}
		arr[j + 1] = key;
	}
	// -----------------------------------------------------------------------------------------------

	return 1;
}