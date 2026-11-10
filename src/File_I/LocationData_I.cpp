
#include "LocationData_I.h"
#include <fstream>
#include<string>
using namespace std;

int LocationData::getLocId(int index) const { return arr[index].locId; }
string LocationData::getLocName(int index) const { return arr[index].locName; }
string LocationData::getLocType(int index) const { return arr[index].locType; }

void LocationData::setLocId(int index, int id) { arr[index].locId = id; }
void LocationData::setLocName(int index, string name) { arr[index].locName = name; }
void LocationData::setLocType(int index, string type) { arr[index].locType = type; }

LocationBlock* LocationData::getArr() const { return arr; }
int LocationData::getCount() const { return count; }

bool LocationData::LOAD(string filePath) {

	ifstream file(filePath);

	if (!file.is_open()) {
		cout << "Cannot open file: " << filePath << endl;
		return 0;
	}

	string word;
	int capacity = 0;
	// sector found check
	bool found = false;
	bool capCheck = 0;

	// read word by word till location sector
	while (file >> word) {
		// comment line, skip the rest of this line
		if (word[0] == '#') {
			getline(file, word);
			continue;
		}

		if (word == "LOCATIONS") {
			found = true;
			file >> capacity;

			if (capacity < 0) {
				cout << "Invalid Location count by user" << endl;
				return 0;
			}

			// alloc array
			arr = new LocationBlock[capacity];

			// loop inside Location Sector, runs only till capacity is reached
			// ws skips whitespace only, so peek() below sees the first char of the next line
			while (count < capacity && file >> ws) {

				// comment line, skip the rest of this line
				if (file.peek() == '#') {
					getline(file, word);
					continue;
				}

				int id = 0;
				string name, type;
				file >> id >> name >> type;

				// bad read, stop here and report after the loop
				if (file.fail()) break;

				//seq check
				if (id != count + 1) {
					cout << "Location ids are not in order" << id << endl;
					return 0;
				}
				// name check
				if (type != "JUNCTION" && type != "BUILDING" && type != "HOSPITAL" && type != "DEPOT" && type != "CHARGING" && type != "COMMAND") {
					cout << "Invalid location type at id " << id << ": " << type << endl;
					return 0;
				}

				// check so that all 3 reads for a index are did correctly
				int next = file.peek();
				if (next != '\n' && next != '\r') {
					cout << "Corrupted data at location sector " << id << endl;
					return 0;
				}

				setLocId(count, id);
				setLocName(count, name);
				setLocType(count, type);

				count++;
			}

			// checked once, after all reads are done
			if (file.fail()) {
				cout << "Read failed while loading locations (bad value or CONNECTIONS came early)" << endl;
				return 0;
			}

			// file ended before capacity was reached
			if (count < capacity) {
				cout << "Invalid Location count by user" << endl;
				return 0;
			}

			// skipping the comments for next sector check
			while (file >> word) {
				if (word[0] == '#') {
					getline(file, word);
					continue;
				}
				break;
			}

			if (word != "CONNECTIONS") {
				cout << "Corrupted data at location sector, CONNECTIONS not found after capacity" << endl;
				return 0;
			}
			break;
		}
	}

	if (!found) {
		cout << "LOCATIONS section not found" << endl;
		return 0;
	}

	return 1;
}