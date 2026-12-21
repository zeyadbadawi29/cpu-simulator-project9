#include "cpu.h"

#include <iostream>

int main() {
    resetCpu();

    dataMemory[10] = 7;

    Instruction testProgram[] = {
        {"LOAD", 0, 10},
        {"STORE", 0, 12},
        {"HALT", 0, 0},
    };
    loadProgram(testProgram, 3);

    std::cout << "Stage      | PC  | Instruction   | Registers\n";
    std::cout << "--------------------------------------------------------------\n";
    run();

    std::cout << "\nResult: R0=" << R[0]
              << "  M[12]=" << dataMemory[12]
              << "  PC=" << PC << "\n";
    return 0;
}
