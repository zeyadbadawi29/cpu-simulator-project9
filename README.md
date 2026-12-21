# Project 9 · CPU Instruction Cycle Simulator (C++)

Computer Organization and Architecture (501305) · Jadara University

Team: Mohammad Al-Haike, Zeyad Ali Rashad Badawi, Ayham Khaled Al-Hammouri, Amen Ali Al-Wahshat

## Processor
- Instruction memory: 16 cells · Data memory: 16 cells
- Registers R0 to R3, all start at 0 · Program counter PC starts at 0
- Every instruction goes through Fetch, Decode, Execute, Memory, Write Back, and the state is printed after each stage

## Files
| File | What is in it |
|---|---|
| `cpu.h` | Shared names: `Instruction`, `program`, `dataMemory`, `R`, `PC`, `current`, stage functions |
| `cpu.cpp` | Tasks 2 and 3: memories, registers, the five stages, LOAD, STORE, HALT, state table |
| `alu_ops.cpp` | Task 4: `doADD`, `doSUB`, `doJUMP` (to be filled in) |
| `main.cpp` | Test program |

## Instruction format
| Instruction | Stored as | Meaning |
|---|---|---|
| `LOAD R0, 10` | `{"LOAD", 0, 10}` | R0 = memory[10] |
| `STORE R0, 12` | `{"STORE", 0, 12}` | memory[12] = R0 |
| `ADD R1, R2` | `{"ADD", 1, 2}` | R1 = R1 + R2 |
| `SUB R1, R2` | `{"SUB", 1, 2}` | R1 = R1 - R2 |
| `JUMP 5` | `{"JUMP", 5, 0}` | PC = 5 (address 0 to 15) |
| `HALT` | `{"HALT", 0, 0}` | stop |

## Build and run
```
g++ -std=c++17 main.cpp cpu.cpp alu_ops.cpp -o cpu
./cpu
```

Expected result of the test program: `R0=7  M[12]=7  PC=3`

## Sample output
```
Fetch      | PC=1  | LOAD R0, 10   | R0=0   R1=0   R2=0   R3=0
Write Back | PC=1  | LOAD R0, 10   | R0=7   R1=0   R2=0   R3=0
Memory     | PC=2  | STORE R0, 12  | R0=7   R1=0   R2=0   R3=0   | M[12]=7
Execute    | PC=3  | HALT          | R0=7   R1=0   R2=0   R3=0
Result: R0=7  M[12]=7  PC=3
```
