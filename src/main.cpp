
#include"./File_I/InputData.h"

using namespace std;

int main() {

	string path = "D:/PROGRAMMING/PROJECTS/DS_PROJ/Autonomous_Disaster_Response_Simulation/data/scenario_provided.txt";

	InputData Input(path);

	if (Input.check) {
		cout << "File Read Successfully!"<<endl;
	}
	else
	cout << "Terminanted" << endl;

	InputData DATA("D:\\PROGRAMMING\\PROJECTS\\DS_PROJ\\Autonomous_Disaster_Response_Simulation\\data\\scenario_provided.txt");


	return 0;

}