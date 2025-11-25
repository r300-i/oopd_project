# oopd_project
OOPD_PROJECT_GRP42
OOPD Project from Group 42 (ECE, 1st year Mtech)

GROUP 42 :

RAHUL - MT25136

ANJANI BHARGAV - MT25098

PRASHANT BAGRI - MT25133

SUKHPREET SINGH - MT25151

Discrete-Event Cellular Network Simulator
This project is a C++ simulation framework that models cellular network behavior across 2G, 3G, 4G, and 5G technologies. It simulates user admissions, bandwidth allocation, and core processing overheads.

Overview
The simulation calculates the maximum capacity of a network by modeling:

Spectrum Limits (Bandwidth, channel width)
Hardware Limits (MIMO antennas)
Processing Limits (Core message overhead)
Implementation Details
The code is split into several modular components: UserDevice, CellTower, and CellularCore. Each network generation (2G, 3G, 4G, 5G) has a specific class that inherits from these base components to enforce its unique rules for bandwidth, users per channel, and message overhead.

The project uses a custom basicIO library with manual system calls for output instead of iostream, and includes try-catch blocks for exception handling.

Build and Run Instructions
Prerequisites
Linux Environment
G++ (GNU C++ Compiler)
NASM
Make (Build tool)
Steps
Open a terminal in the project directory.

Build the simulator:

make
Run the simulation:

./sim_opt
To clean up build files:

make clean
Expected Output
The program will output a report for each network generation, showing the total connected users, total message load, and the number of theoretical cores needed for full capacity (on 4G/5G).
