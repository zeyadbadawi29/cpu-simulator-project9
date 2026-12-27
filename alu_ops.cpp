// Task 4 - ADD, SUB, JUMP and error protection (Ayham Khaled Al-Hammouri)

#include "cpu.h"

#include <string>

void doADD(int a, int b) {
    if (!validRegister(a) || !validRegister(b)) {
        stopWithError("invalid register index in ADD");
        return;
    }
    R[a] = R[a] + R[b];
}

void doSUB(int a, int b) {
    if (!validRegister(a) || !validRegister(b)) {
        stopWithError("invalid register index in SUB");
        return;
    }
    R[a] = R[a] - R[b];
}

void doJUMP(int addr) {
    if (!validAddress(addr)) {
        stopWithError("invalid jump address " + std::to_string(addr));
        return;
    }
    PC = addr;
}
