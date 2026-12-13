# 16-Bit CPU Simulator

A C++ implementation of a simplified computer architecture with registers, memory, and instruction execution capabilities.

cpu-simulator/
├── README.md              # Project documentation (you just created this!)
├── src/                   # Source code directory
│   ├── main.cpp
│   ├── processor.cpp
│   ├── processor.h
│   ├── memory.cpp
│   ├── memory.h
│   ├── register.cpp
│   ├── register.h
│   ├── stringutils.cpp
│   └── stringutils.h
├── instructions.txt       # Example assembly code file
└── LICENSE               # Optional license file

## 📋 Overview

This project simulates a 16-bit CPU that can execute a custom assembly language. It demonstrates core computer architecture concepts including instruction fetching, decoding, and execution.

## 🏗️ Architecture

The simulator follows a modular three-tier design:

- **Register Class** - Manages four 16-bit general-purpose registers (AX, BX, CX, DX)
- **Memory Class** - Provides 64KB of simulated RAM with read/write functionality
- **Processor Class** - Fetches, decodes, and executes assembly instructions

## 💻 Supported Instructions

| Instruction | Description | Notes |
|-------------|-------------|-------|
| `MOV dest, src` | Move data from source to destination | Dest: register or memory, Source: register/memory/immediate |
| `ADD op1, op2` | Add two operands | Result stored in AX |
| `SUB op1, op2` | Subtract op2 from op1 | Result stored in AX |
| `MUL op1, op2` | Multiply two operands | Result stored in AX |
| `DIV op1, op2` | Divide op1 by op2 | Division by zero checked |
| `HLT` | Halt program execution | Displays final state |

## 📝 Operand Types

The simulator supports three operand formats:

- **Registers:** `AX`, `BX`, `CX`, `DX`
- **Memory:** `[address]` where address is 0-65535
- **Immediate:** `0` through `65535`

## 🚀 Usage

1. Prepare an `instructions.txt` file with assembly code
2. Run the program
3. View execution trace and final state

### Example Instructions File:
```
MOV AX, 10
MOV BX, 5
ADD AX, BX
MOV [0], AX
HLT
```

## 🔧 Technical Details

- **Language:** C++
- **Bit Width:** 16-bit
- **Memory:** 64KB (65,536 locations)
- **Instruction Format:** `OPCODE operand1, operand2`

## 📁 Project Structure

```
├── main.cpp          # Entry point - reads instructions and runs processor
├── register.cpp      # Register class implementation
├── register.h        # Register class declaration
├── memory.cpp        # Memory class implementation
├── memory.h          # Memory class declaration
├── processor.cpp     # Processor class implementation
├── processor.h       # Processor class declaration
├── stringutils.cpp   # String utilities implementation
└── stringutils.h     # String utilities declaration
```

## 🎯 Learning Objectives

This project demonstrates:
- Object-oriented design principles
- CPU instruction pipeline simulation
- Memory management and addressing
- String parsing and validation
- Error handling in system software

## 📚 Academic Context

Course: Computer Architecture / Systems Programming  
Duration: Weeks-long academic assignment

## 🧪 Testing

The processor provides detailed execution output including:
- Current program counter (PC) value
- Instruction being executed
- Final register state
- First 16 memory locations

## 📜 License

Educational project - free to use for learning purposes

---
*Built as part of Computer Architecture coursework*
