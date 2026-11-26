#include "File_I/InputData.h"
#include "SIMULATION/Simulation.h"

using namespace std;

int main(int argc, char** argv) {
    string path = "C:\\Users\\kDolphin\\Downloads\\Autonomous_Disaster_Response_Simulation\\data\\scenario_provided.txt";
    string logPath = "C:\\Users\\kDolphin\\Downloads\\Autonomous_Disaster_Response_Simulation\\Output\\test.csv";

    if (argc > 1) {
        path = argv[1];
    }
    if (argc > 2) {
        logPath = argv[2];
    }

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
