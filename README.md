# Project 9 · CPU Instruction Cycle Simulator (C++)

Computer Organization and Architecture (501305) · Jadara University

## Team
| Student | ID | Section | Tasks |
|---|---|---|---|
| Zeyad Adli Rashad Badawi | 202420758 | 3 | 1. Block diagram, flowchart and test plan · 6. Midterm demo · 7. Six tests with screenshots |
| Mohammad Al-Haike | 202512145 | 7 | 2. Memory, registers, PC and state table · 3. Five stages with LOAD, STORE and HALT |
| Ayham Khaled Al-Hammouri | 202510646 | 7 | 4. ADD, SUB, JUMP and error protection |
| Amen Ali Al-Wahshat | 202410161 | 7 | 5. Main menu, step-by-step mode and merging the program |

Shared by all members: 8. Final report · 9. Committee presentation

## Processor
- Instruction memory: 16 cells · Data memory: 16 cells
- Registers R0 to R3, all start at 0 · Program counter PC starts at 0
- Six instructions: LOAD, STORE, ADD, SUB, JUMP, HALT
- Every instruction goes through Fetch, Decode, Execute, Memory, Write Back, and the state is printed after each stage
- HALT stops after Execute. A bad register, a bad address, an unknown instruction or a PC outside 0–15 stops the CPU with an error message
- `run()` stops after 100 cycles, so a program that loops forever still ends

## Files
| File | What is in it | Task |
|---|---|---|
| `cpu.h` | Shared names: `Instruction`, `program`, `dataMemory`, `R`, `PC`, `current`, stage functions | 2, 3 |
| `cpu.cpp` | Memories, registers, the five stages, LOAD, STORE, HALT, error checks in Decode, state table | 2, 3 |
| `alu_ops.cpp` | `doADD`, `doSUB`, `doJUMP` with register and address checks | 4 |
| `menu.h`, `menu.cpp` | Main menu and step-by-step mode | 5 |
| `main.cpp` | Starts the menu | 5 |
| `docs/diagrams/` | CPU block diagram and five-stage flowchart (`.drawio` and `.png`) | 1 |
| `tests/` | Test plan, test logs, `plan_tests.cpp`, and the six screenshots | 1, 6, 7 |
| `reports/` | Task 7 report and the final report | 7, 8 |
| `presentation/` | Committee presentation (`.pptx` and `.pdf`) | 9 |

## Instruction format
| Instruction | Typed in the menu as | Meaning |
|---|---|---|
| `LOAD R0, 10` | `LOAD 0 10` | R0 = memory[10] |
| `STORE R0, 12` | `STORE 0 12` | memory[12] = R0 |
| `ADD R1, R2` | `ADD 1 2` | R1 = R1 + R2 |
| `SUB R1, R2` | `SUB 1 2` | R1 = R1 - R2 |
| `JUMP 5` | `JUMP 5 0` | PC = 5 (address 0 to 15) |
| `HALT` | `HALT 0 0` | stop |

## Build and run
```
g++ -std=c++17 main.cpp cpu.cpp alu_ops.cpp menu.cpp -o cpu
./cpu
```
With Visual Studio (Developer Command Prompt):
```
cl /EHsc /std:c++17 main.cpp cpu.cpp alu_ops.cpp menu.cpp /Fe:cpu.exe
cpu.exe
```
Tested with MSVC (`/W4`, no warnings).

## Menu
```
1. Load sample program (M[10]=7)
2. Load custom program
3. Set data memory value
4. Run full execution
5. Step-by-step execution
6. Inspect registers & memory
7. Reset CPU
0. Exit
```

## Sample output (options 1 then 4)
```
Stage       PC     Instruction    Registers
-------------------------------------------------------------
Fetch       PC=1   LOAD R0, 10    R0=0    R1=0    R2=0    R3=0
Write Back  PC=1   LOAD R0, 10    R0=7    R1=0    R2=0    R3=0
Memory      PC=2   STORE R0, 12   R0=7    R1=0    R2=0    R3=0    | M[12]=7
Execute     PC=3   HALT           R0=7    R1=0    R2=0    R3=0
```
Final state (option 6): `R0=7  M[12]=7  PC=3`

## Tests
- `tests/Menu_Tests_Log.txt`: 14 tests typed into the menu, all passed
- `tests/Test_Plan_B-I_Log.txt`: test plan cases B–I (ADD, SUB, JUMP, bounds), all passed
- `tests/screenshots/`: the six Task 7 tests run in a real console
