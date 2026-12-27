// Tasks 2 and 3 - CPU core and five-stage instruction cycle (Mohammad Al-Haike)

#include "cpu.h"

#include <iomanip>
#include <iostream>

Instruction program[MEMORY_SIZE];
int dataMemory[MEMORY_SIZE];
int R[REGISTER_COUNT];
int PC = 0;
Instruction current = {"EMPTY", 0, 0};
OpCode currentCode = OP_UNKNOWN;
bool running = true;

static int memoryValue = 0;
static int changedCell = -1;

bool validRegister(int r) {
    return r >= 0 && r < REGISTER_COUNT;
}

bool validAddress(int addr) {
    return addr >= 0 && addr < MEMORY_SIZE;
}

void stopWithError(const std::string& message) {
    std::cout << "Error: " << message << " -> CPU stopped\n";
    running = false;
}

static std::string instructionText(const Instruction& ins) {
    if (ins.op == "LOAD" || ins.op == "STORE") {
        return ins.op + " R" + std::to_string(ins.a) + ", " + std::to_string(ins.b);
    }
    if (ins.op == "ADD" || ins.op == "SUB") {
        return ins.op + " R" + std::to_string(ins.a) + ", R" + std::to_string(ins.b);
    }
    if (ins.op == "JUMP") {
        return ins.op + " " + std::to_string(ins.a);
    }
    return ins.op;
}

void resetCpu() {
    for (int i = 0; i < MEMORY_SIZE; ++i) {
        program[i] = {"EMPTY", 0, 0};
        dataMemory[i] = 0;
    }
    for (int i = 0; i < REGISTER_COUNT; ++i) {
        R[i] = 0;
    }
    PC = 0;
    current = {"EMPTY", 0, 0};
    currentCode = OP_UNKNOWN;
    running = true;
    memoryValue = 0;
    changedCell = -1;
}

void loadProgram(const Instruction code[], int count) {
    for (int i = 0; i < count && i < MEMORY_SIZE; ++i) {
        program[i] = code[i];
    }
}

void printState(const std::string& stage, int cell) {
    std::cout << std::left << std::setw(11) << stage
              << " PC=" << std::setw(3) << PC
              << " " << std::setw(14) << instructionText(current)
              << " R0=" << std::setw(4) << R[0]
              << " R1=" << std::setw(4) << R[1]
              << " R2=" << std::setw(4) << R[2]
              << " R3=" << std::setw(4) << R[3];
    if (cell >= 0) {
        std::cout << " | M[" << cell << "]=" << dataMemory[cell];
    }
    std::cout << "\n";
}

void fetch() {
    if (!validAddress(PC)) {
        stopWithError("PC is outside instruction memory");
        return;
    }
    current = program[PC];
    PC = PC + 1;
    printState("Fetch");
}

void decode() {
    if (current.op == "LOAD") currentCode = OP_LOAD;
    else if (current.op == "STORE") currentCode = OP_STORE;
    else if (current.op == "ADD") currentCode = OP_ADD;
    else if (current.op == "SUB") currentCode = OP_SUB;
    else if (current.op == "JUMP") currentCode = OP_JUMP;
    else if (current.op == "HALT") currentCode = OP_HALT;
    else currentCode = OP_UNKNOWN;

    if (currentCode == OP_UNKNOWN) {
        stopWithError("unknown instruction " + current.op);
        return;
    }

    if ((currentCode == OP_LOAD || currentCode == OP_STORE) &&
        (!validRegister(current.a) || !validAddress(current.b))) {
        stopWithError("bad register or address in " + instructionText(current));
        return;
    }

    if ((currentCode == OP_ADD || currentCode == OP_SUB) &&
        (!validRegister(current.a) || !validRegister(current.b))) {
        stopWithError("bad register index in " + instructionText(current));
        return;
    }

    if (currentCode == OP_JUMP && !validAddress(current.a)) {
        stopWithError("invalid jump address in " + instructionText(current));
        return;
    }

    printState("Decode");
}

void execute() {
    switch (currentCode) {
        case OP_HALT:
            running = false;
            break;
        case OP_ADD:
            doADD(current.a, current.b);
            break;
        case OP_SUB:
            doSUB(current.a, current.b);
            break;
        case OP_JUMP:
            doJUMP(current.a);
            break;
        default:
            break;
    }
    printState("Execute");
}

void memoryStage() {
    changedCell = -1;
    if (currentCode == OP_LOAD) {
        memoryValue = dataMemory[current.b];
    } else if (currentCode == OP_STORE) {
        dataMemory[current.b] = R[current.a];
        changedCell = current.b;
    }
    printState("Memory", changedCell);
}

void writeBack() {
    if (currentCode == OP_LOAD) {
        R[current.a] = memoryValue;
    }
    printState("Write Back");
}

void runCycle() {
    fetch();
    if (!running) return;
    decode();
    if (!running) return;
    execute();
    if (!running) return;
    memoryStage();
    if (!running) return;
    writeBack();
    std::cout << "\n";
}

void run(int maxCycles) {
    int cycles = 0;
    while (running && cycles < maxCycles) {
        runCycle();
        ++cycles;
    }
    if (running) {
        std::cout << "Stopped after " << maxCycles << " cycles\n";
    }
}
