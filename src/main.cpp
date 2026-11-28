#include "File_I/InputData.h"
#include "SIMULATION/Simulation.h"

using namespace std;

int main() {
    string file = __FILE__;
    string src = file.substr(0, file.find_last_of("/\\"));
    string root = src.substr(0, src.find_last_of("/\\"));
    string path = root + "/data/scenario_provided.txt";
    string logPath = root + "/Output/test.csv";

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
