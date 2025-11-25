#include <iostream>
#include "basicIO.h"
#include "CommunicationTech.h"
#include "CellTower.h"
#include "CellularCore.h"
#include "TemplateUtilities.h"   // for SimulationError

// Helper to read a positive integer
int readPositiveInt(const char* prompt) {
    io.outputstring(prompt);
    int v = io.inputint();
    if (v < 0) v = 0;
    return v;
}

int main() {
    try {
        // Core with default values
        CellularCore core(100000, 20.0);

        while (true) {
            io.outputstring("\nSelect Scenario:\n");
            io.outputstring(" [1] 2G (TDMA)\n");
            io.outputstring(" [2] 3G (CDMA)\n");
            io.outputstring(" [3] 4G (OFDM + up to 4x MIMO)\n");
            io.outputstring(" [4] 5G (10 MHz @ 1800 MHz + up to 16x MIMO)\n");
            io.outputstring(" [0] Exit\n");
            io.outputstring("> ");

            int choice = io.inputint();
            if (choice == 0) break;

            CommunicationTech* tech = nullptr;
            double dataRatioFor2G = 1.0;

            if (choice == 1) {
                tech = new TwoG();
                dataRatioFor2G = 0.6;
            }
            else if (choice == 2) tech = new ThreeG();
            else if (choice == 3) tech = new FourG();
            else if (choice == 4) tech = new FiveG();
            else {
                io.outputstring("Invalid choice. Try again.\n");
                continue;
            }

            int users = readPositiveInt("Enter number of users: ");
            CellTower tower(tech, &core);

            tower.printReport(users, dataRatioFor2G);
        }

        io.outputstring("Exiting simulator. Goodbye.\n");
        io.terminate();
    }
    catch (const SimulationError &e) {
        io.errorstring(("Simulation error: " + std::string(e.what()) + "\n").c_str());
        return 2;
    }
    catch (const std::exception &e) {
        io.errorstring(("Unhandled exception: " + std::string(e.what()) + "\n").c_str());
        return 3;
    }

    return 0;
}
