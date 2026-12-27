// Task 5 - Main menu and step-by-step mode (Amen Ali Al-Wahshat)

#include "menu.h"
#include "cpu.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static void printTableHeader() {
    // Column widths match printState(): stage 11 + space, "PC=" + 3 + space, instruction 14 + space
    std::cout << std::left << std::setw(12) << "Stage"
              << std::setw(7) << "PC"
              << std::setw(15) << "Instruction"
              << "Registers\n";
    std::cout << "-------------------------------------------------------------\n";
}

// Option 4 and 5 need a loaded program and a CPU that is not stopped
static bool readyToRun() {
    if (!running) {
        std::cout << "CPU is stopped (HALT or error). Load a program (1 or 2) or reset (7) first.\n";
        return false;
    }
    return true;
}

static void inspectMemory() {
    std::cout << "\n--- Registers ---\n";
    for (int i = 0; i < REGISTER_COUNT; ++i) {
        std::cout << "R" << i << "=" << R[i] << ((i == REGISTER_COUNT - 1) ? "\n" : "\t");
    }

    std::cout << "\n--- Data Memory (0..15) ---\n";
    for (int i = 0; i < MEMORY_SIZE; ++i) {
        std::cout << "M[" << i << "]=" << dataMemory[i]
                  << ((i % 4 == 3) ? "\n" : "\t");
    }

    std::cout << "\n--- Instruction Memory (0..15) ---\n";
    for (int i = 0; i < MEMORY_SIZE; ++i) {
        if (program[i].op != "EMPTY") {
            std::cout << "[" << i << "] " << program[i].op
                      << " " << program[i].a << ", " << program[i].b << "\n";
        }
    }
    std::cout << "PC=" << PC << " | running=" << (running ? "true" : "false") << "\n\n";
}

static void loadSampleProgram() {
    resetCpu();
    dataMemory[10] = 7;

    Instruction sample[] = {
        {"LOAD", 0, 10},
        {"STORE", 0, 12},
        {"HALT", 0, 0}
    };
    loadProgram(sample, 3);
    std::cout << "Sample program loaded (M[10]=7, LOAD R0,10 -> STORE R0,12 -> HALT).\n";
}

static void loadCustomProgram() {
    int count = 0;
    std::cout << "Enter number of instructions (1.." << MEMORY_SIZE << "): ";
    if (!(std::cin >> count) || count <= 0 || count > MEMORY_SIZE) {
        clearInput();
        std::cout << "Invalid instruction count.\n";
        return;
    }

    resetCpu();
    Instruction prog[MEMORY_SIZE];
    for (int i = 0; i < count; ++i) {
        prog[i] = {"EMPTY", 0, 0};
        std::cout << "Instruction [" << i << "] (OP a b, e.g. LOAD 0 10 or HALT 0 0): ";
        if (!(std::cin >> prog[i].op >> prog[i].a >> prog[i].b)) {
            if (std::cin.eof()) {
                std::cout << "\nInput ended. Program not loaded.\n";
                return;
            }
            clearInput();
            std::cout << "Invalid instruction: a and b must be numbers. Try again.\n";
            --i;  // ask for the same instruction again
        }
    }
    loadProgram(prog, count);
    clearInput();
    std::cout << "Custom program loaded.\n";
}

static void setDataMemoryValue() {
    int addr = -1, val = 0;
    std::cout << "Enter data memory address (0.." << MEMORY_SIZE - 1 << ") and value: ";
    if (!(std::cin >> addr >> val) || addr < 0 || addr >= MEMORY_SIZE) {
        clearInput();
        std::cout << "Invalid memory address.\n";
        return;
    }
    dataMemory[addr] = val;
    clearInput();
    std::cout << "Updated M[" << addr << "] = " << val << "\n";
}

void stepByStepMode(int maxCycles) {
    int cycles = 0;
    std::string cmd;
    if (!readyToRun()) return;
    clearInput();

    printTableHeader();
    while (running && cycles < maxCycles) {
        std::cout << "\n[Cycle " << (cycles + 1) << "] "
                  << "Enter=next step | m=memory | c=run to end | q=menu: ";
        std::getline(std::cin, cmd);

        if (cmd == "q" || cmd == "Q") {
            std::cout << "Exiting step-by-step mode.\n";
            return;
        }
        if (cmd == "m" || cmd == "M") {
            inspectMemory();
            continue;
        }
        if (cmd == "c" || cmd == "C") {
            run(maxCycles - cycles);
            return;
        }

        runCycle();
        ++cycles;
    }

    if (!running) {
        std::cout << "CPU halted or stopped on error after " << cycles << " cycle(s).\n";
    } else {
        std::cout << "Reached maxCycles (" << maxCycles << ").\n";
    }
}

void runMenu() {
    int choice = -1;
    while (true) {
        std::cout << "\n=== CPU Simulator Menu ===\n"
                  << "1. Load sample program (M[10]=7)\n"
                  << "2. Load custom program\n"
                  << "3. Set data memory value\n"
                  << "4. Run full execution\n"
                  << "5. Step-by-step execution\n"
                  << "6. Inspect registers & memory\n"
                  << "7. Reset CPU\n"
                  << "0. Exit\n"
                  << "Choice: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) return;  // input closed: leave instead of looping forever
            clearInput();
            std::cout << "Invalid input.\n";
            continue;
        }

        switch (choice) {
            case 1: loadSampleProgram(); break;
            case 2: loadCustomProgram(); break;
            case 3: setDataMemoryValue(); break;
            case 4:
                if (!readyToRun()) break;
                printTableHeader();
                run(100);
                break;
            case 5: stepByStepMode(100); break;
            case 6: inspectMemory(); break;
            case 7:
                resetCpu();
                std::cout << "CPU reset.\n";
                break;
            case 0: return;
            default: std::cout << "Unknown option.\n"; break;
        }
    }
}
