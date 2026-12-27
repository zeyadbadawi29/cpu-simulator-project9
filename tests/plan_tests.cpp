// Runs test plan cases B-I from 05 - Testing/02_Test_Plan.txt on the final source files
#include "../cpu.h"
#include <iostream>

static void show(const char* t) { std::cout << "\n=== " << t << " ===\n"; }
static void regs() {
    std::cout << "-> PC=" << PC << " R0=" << R[0] << " R1=" << R[1] << " R2=" << R[2]
              << " R3=" << R[3] << " running=" << (running ? "true" : "false") << "\n";
}

int main() {
    show("B. ADD / SUB  (M[10]=7, M[11]=3)");
    resetCpu(); dataMemory[10] = 7; dataMemory[11] = 3;
    { Instruction p[] = {{"LOAD",1,10},{"LOAD",2,11},{"ADD",1,2},{"SUB",1,2},{"HALT",0,0}}; loadProgram(p,5); }
    run(); regs();

    show("C. Direct JUMP 5  (M[10]=7, M[11]=3)");
    resetCpu(); dataMemory[10] = 7; dataMemory[11] = 3;
    { Instruction p[] = {{"JUMP",5,0},{"LOAD",0,10},{"HALT",0,0},{"HALT",0,0},{"HALT",0,0},{"LOAD",1,11},{"HALT",0,0}}; loadProgram(p,7); }
    run(); regs();

    show("D. Zero result  (M[10]=4)");
    resetCpu(); dataMemory[10] = 4;
    { Instruction p[] = {{"LOAD",1,10},{"LOAD",2,10},{"SUB",1,2},{"HALT",0,0}}; loadProgram(p,4); }
    run(); regs();

    show("E. Register bounds, isolated calls");
    int bad[4][2] = {{-1,1},{4,1},{1,-1},{1,4}};
    for (auto& c : bad) {
        resetCpu(); R[1] = 5;
        std::cout << "doADD(" << c[0] << "," << c[1] << "): "; doADD(c[0], c[1]); regs();
        resetCpu(); R[1] = 5;
        std::cout << "doSUB(" << c[0] << "," << c[1] << "): "; doSUB(c[0], c[1]); regs();
    }
    resetCpu(); R[0] = 7; R[3] = 2; std::cout << "doADD(0,3) with R0=7 R3=2: "; doADD(0,3); regs();
    resetCpu(); R[0] = 7; R[3] = 2; std::cout << "doSUB(0,3) with R0=7 R3=2: "; doSUB(0,3); regs();

    show("F. Jump bounds, isolated calls, start PC=3");
    int targets[4] = {0, 15, -1, 16};
    for (int t : targets) {
        resetCpu(); PC = 3;
        std::cout << "doJUMP(" << t << "): "; doJUMP(t); regs();
    }

    show("G. Invalid JUMP stops execution (target -1, then 16; M[10]=7)");
    int gt[2] = {-1, 16};
    for (int t : gt) {
        resetCpu(); dataMemory[10] = 7;
        Instruction p[] = {{"JUMP",t,0},{"LOAD",0,10},{"HALT",0,0}}; loadProgram(p,3);
        run(); regs();
    }

    show("H. Valid upper boundary: JUMP 15, HALT at 15");
    resetCpu(); program[0] = {"JUMP",15,0}; program[15] = {"HALT",0,0};
    run(); regs();

    show("I. Ordinary int values: R0=2, R3=7, doSUB(0,3)");
    resetCpu(); R[0] = 2; R[3] = 7; doSUB(0,3); regs();
    return 0;
}
