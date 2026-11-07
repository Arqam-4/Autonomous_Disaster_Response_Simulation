#include"parameterData_I.h"

using namespace std;

bool ParameterData::Load(string filePath) {
	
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

		// loop exit condition, when PRAMS are all read
		if (temp1 == "LOCATIONS") {
			break;
		}

		//base Case
		if (temp1 == "PARAM") {
			int tempval1;
			Ifile >> temp1;
			//cases for each variable
			if (temp1 == "max_steps") {
				Ifile >> tempval1;
				max_steps = tempval1;
				count++;
			}
			else if (temp1 == "speed") {
				Ifile >> tempval1;
				speed = tempval1;
				count++;
			}
			else if (temp1 == "battery_per_cost_unit") {
				Ifile >> tempval1;
				battery_per_cost_unit = tempval1;
				count++;
			}
			else if (temp1 == "battery_per_work_step") {
				Ifile >> tempval1;
				battery_per_work_step = tempval1;
				count++;
			}
			else if (temp1 == "recharge_per_step") {
				Ifile >> tempval1;
				recharge_per_step = tempval1;
				count++;
			}
			else {
				cout << "INVALID PARAMETER NAME" << endl;
				return 0;
			}
		}
		// Line skip cases
		else if (temp1[0] == '#') {
			//ignore the line till the endl
			Ifile.ignore(1000, '\n');
			// go for next line
			continue;
		}
		else if (temp1 == "SCENARIO") {
			Ifile >> temp1;
			cout << "SCENARIO: " << temp1 << endl;
		}
		else {
			cout << "UNEXPPECTED INPUT IN PARAMETERS" << endl;
			return 0;
		}

	}

	// bad read check
	if (Ifile.fail()) {
		cout << "(PARAM) Bad value " << endl;
		return 0;
	}

	// Range checks for parameters
	if (max_steps <= 0 || speed <= 0) {
		cout << "max_steps and speed must be greater than 0" << endl;
		return 0;
	}
	if (battery_per_cost_unit < 0 || battery_per_work_step < 0 || recharge_per_step < 0) {
		cout << "Battery values cannot be negative" << endl;
		return 0;
	}

	if (count != 5) {
		cout << "Less Parameters than expected" << endl;
		return 0;
	}
	// closing input case
	Ifile.close();
	return 1;

}

// getters
int ParameterData::getMaxSteps() const {
	return max_steps;
}

int ParameterData::getSpeed() const {
	return speed;
}

int ParameterData::getBatteryPerCostUnit() const {
	return battery_per_cost_unit;
}

int ParameterData::getBatteryPerWorkStep() const {
	return battery_per_work_step;
}

int ParameterData::getRechargePerStep() const {
	return recharge_per_step;
}

// if two same PARAM  lines count will still be 5 but one pram will be missing, add 5 checks, one for each var.