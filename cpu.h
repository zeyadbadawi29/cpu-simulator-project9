#ifndef CPU_H
#define CPU_H

#include <string>

const int MEMORY_SIZE = 16;
const int REGISTER_COUNT = 4;

struct Instruction {
    std::string op;
    int a;
    int b;
};

enum OpCode { OP_LOAD, OP_STORE, OP_ADD, OP_SUB, OP_JUMP, OP_HALT, OP_UNKNOWN };

extern Instruction program[MEMORY_SIZE];
extern int dataMemory[MEMORY_SIZE];
extern int R[REGISTER_COUNT];
extern int PC;
extern Instruction current;
extern OpCode currentCode;
extern bool running;

void resetCpu();
void loadProgram(const Instruction code[], int count);
void printState(const std::string& stage, int changedCell = -1);

void fetch();
void decode();
void execute();
void memoryStage();
void writeBack();
void runCycle();
void run(int maxCycles = 100);

void doADD(int a, int b);
void doSUB(int a, int b);
void doJUMP(int addr);

#endif
