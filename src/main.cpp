#include "File_I/InputData.h"
#include "SIMULATION/Simulation.h"

using namespace std;

int main() {
    string path = "C:\\Users\\kDolphin\\Downloads\\Autonomous_Disaster_Response_Simulation\\data\\scenario_provided.txt";
    string logPath = "C:\\Users\\kDolphin\\Downloads\\Autonomous_Disaster_Response_Simulation\\Output\\test.csv";

    InputData input(path);

    if (!input.check) {
        cout << "Terminated" << endl;
        return 1;
    }

    Simulation sim(input, logPath);
    sim.setShowOnScreen(true);
    sim.run();
    sim.showFinalStats();

    return 0;
}
