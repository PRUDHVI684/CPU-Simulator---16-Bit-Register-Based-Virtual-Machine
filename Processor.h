
#include <iostream>
#include <string>
#include <cstdint>
#include "StringUtils.h"
#include "Register.h"
#include "Memory.h"

using namespace std;

class Processor
{
private:

    Register reg;
    Memory mem;

    int PC;

    enum OperandType
    {
        REGISTER,
        MEMORY,
        IMMEDIATE,
        INVALID
    };



    OperandType identifyOperand(string operand);

    bool parseUnsigned16(string str, uint16_t &value);

    bool getMemoryAddress(string operand, int &address);

    bool getOperandValue(string operand, uint16_t &value);

    bool parseInstruction(
        string instruction,
        string &opcode,
        string &op1,
        string &op2
    );

    bool executeMOV(string op1, string op2);

    bool executeArithmetic(
        string opcode,
        string op1,
        string op2
    );

public:

    Processor();

    bool executeProgram(string instructions[], int count);
};
