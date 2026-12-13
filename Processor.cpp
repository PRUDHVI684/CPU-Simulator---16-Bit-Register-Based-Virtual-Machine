
#include "Processor.h"
#include "StringUtils.h"

#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cstdint>
#include <cctype>

using namespace std;


// Constructor
Processor::Processor()
{
    PC = 0;
}


// Convert string into unsigned 16-bit value
bool Processor::parseUnsigned16(string str, uint16_t &value)
{
    str = StringUtils::trim(str);

    if(str.empty())
        return false;

    for(size_t i = 0; i < str.length(); i++)
    {
        if(!isdigit(static_cast<unsigned char>(str[i])))
            return false;
    }

    try
    {
        size_t pos;

        unsigned long long temp = stoull(str, &pos);

        if(pos != str.length())
            return false;

        if(temp > 65535)
            return false;

        value = static_cast<uint16_t>(temp);

        return true;
    }
    catch(...)
    {
        return false;
    }
}


// Identify operand type
Processor::OperandType
Processor::identifyOperand(string operand)
{
    operand = StringUtils::trim(operand);

    operand = StringUtils::toUpper(operand);

    if(operand == "AX" ||
       operand == "BX" ||
       operand == "CX" ||
       operand == "DX")
    {
        return REGISTER;
    }

    if(operand.length() >= 2 &&
       operand[0] == '[' &&
       operand[operand.length() - 1] == ']')
    {
        return MEMORY;
    }

    uint16_t value;

    if(parseUnsigned16(operand, value))
        return IMMEDIATE;

    return INVALID;
}


// Extract memory address from [address]
bool Processor::getMemoryAddress(
    string operand,
    int &address)
{
    operand = StringUtils::trim(operand);

    if(operand.length() < 3)
        return false;

    if(operand[0] != '[' ||
       operand[operand.length() - 1] != ']')
        return false;

    string addressStr =
        operand.substr(1, operand.length() - 2);

    addressStr = StringUtils::trim(addressStr);

    if(addressStr.empty())
        return false;

    for(size_t i = 0; i < addressStr.length(); i++)
    {
        if(!isdigit(static_cast<unsigned char>(addressStr[i])))
            return false;
    }

    try
    {
        size_t pos;

        unsigned long long temp =
            stoull(addressStr, &pos);

        if(pos != addressStr.length())
            return false;

        if(temp >= 65536)
            return false;

        address = static_cast<int>(temp);

        return true;
    }
    catch(...)
    {
        return false;
    }
}


// Get value from register, memory or immediate
bool Processor::getOperandValue(
    string operand,
    uint16_t &value)
{
    operand = StringUtils::trim(operand);

    OperandType type = identifyOperand(operand);

    if(type == REGISTER)
    {
        return reg.getRegister(
            StringUtils::toUpper(operand), value);
    }

    else if(type == MEMORY)
    {
        int address;
        int memoryValue;

        if(!getMemoryAddress(operand, address))
            return false;

        if(!mem.read(address, memoryValue))
            return false;

        if(memoryValue < 0 || memoryValue > 65535)
            return false;

        value = static_cast<uint16_t>(memoryValue);

        return true;
    }

    else if(type == IMMEDIATE)
    {
        return parseUnsigned16(operand, value);
    }

    return false;
}


// Parse instruction into opcode and operands
bool Processor::parseInstruction(
    string instruction,
    string &opcode,
    string &op1,
    string &op2)
{
    instruction = StringUtils::trim(instruction);

    if(instruction.empty())
        return false;

    stringstream ss(instruction);

    ss >> opcode;

    opcode = StringUtils::toUpper(opcode);

    string remaining;

    getline(ss, remaining);

    remaining = StringUtils::trim(remaining);

    op1 = "";
    op2 = "";

    // HLT does not need operands
    if(opcode == "HLT")
    {
        if(!remaining.empty())
            return false;

        return true;
    }

    // Other instructions require two operands
    if(remaining.empty())
        return false;

    size_t comma = remaining.find(',');

    if(comma == string::npos)
        return false;

    // Reject extra commas
    if(remaining.find(',', comma + 1) != string::npos)
        return false;

    op1 = StringUtils::trim(
        remaining.substr(0, comma));

    op2 = StringUtils::trim(
        remaining.substr(comma + 1));

    if(op1.empty() || op2.empty())
        return false;

    // Normalize register names
    op1 = StringUtils::toUpper(op1);
    op2 = StringUtils::toUpper(op2);

    return true;
}


// Execute MOV instruction
bool Processor::executeMOV(string op1, string op2)
{
    uint16_t value;

    // Read source value
    if(!getOperandValue(op2, value))
    {
        cout << "Invalid MOV source operand!\n";
        return false;
    }

    OperandType destination = identifyOperand(op1);

    // Destination is register
    if(destination == REGISTER)
    {
        return reg.setRegister(
            StringUtils::toUpper(op1), value);
    }

    // Destination is memory
    else if(destination == MEMORY)
    {
        int address;

        if(!getMemoryAddress(op1, address))
        {
            cout << "Invalid memory destination address!\n";
            return false;
        }

        return mem.write(address, value);
    }

    cout << "Invalid MOV destination!\n";

    return false;
}


// Execute ADD, SUB, MUL and DIV
bool Processor::executeArithmetic(
    string opcode,
    string op1,
    string op2)
{
    uint16_t value1, value2;

    // Read first operand
    if(!getOperandValue(op1, value1))
    {
        cout << "Invalid first arithmetic operand!\n";
        return false;
    }

    // Read second operand
    if(!getOperandValue(op2, value2))
    {
        cout << "Invalid second arithmetic operand!\n";
        return false;
    }

    int64_t result = 0;

    if(opcode == "ADD")
    {
        result = (int64_t)value1 + value2;
    }

    else if(opcode == "SUB")
    {
        result = (int64_t)value1 - value2;
    }

    else if(opcode == "MUL")
    {
        result = (int64_t)value1 * value2;
    }

    else if(opcode == "DIV")
    {
        if(value2 == 0)
        {
            cout << "Error: Division by zero!\n";
            return false;
        }

        result = value1 / value2;
    }

    else
    {
        cout << "Unknown arithmetic operation!\n";
        return false;
    }

    // Store result in AX using 16-bit wraparound
    return reg.setRegister(
        "AX",
        static_cast<uint16_t>(result)
    );
}


// Execute complete program
bool Processor::executeProgram(string instructions[], int count)
{
    PC = 0;

    while(PC < count)
    {
        string opcode, op1, op2;

        cout << "\nPC = " << PC << endl;

        cout << "Instruction: "
             << instructions[PC] << endl;

        if(!parseInstruction(
            instructions[PC],
            opcode,
            op1,
            op2))
        {
            cout << "Error: Invalid instruction format at PC = "
                 << PC << endl;

            return false;
        }

        // HLT
        if(opcode == "HLT")
        {
            cout << "\nProgram halted!\n";

            reg.display();

            mem.displayFirst16();

            return true;
        }

        bool status = false;

        // MOV
        if(opcode == "MOV")
        {
            status = executeMOV(op1, op2);

            if(!status)
                cout << "MOV execution failed!\n";
        }

        // Arithmetic
        else if(opcode == "ADD" ||
                opcode == "SUB" ||
                opcode == "MUL" ||
                opcode == "DIV")
        {
            status = executeArithmetic(opcode, op1, op2);

            if(!status)
                cout << "Arithmetic execution failed!\n";
        }

        // Unknown opcode
        else
        {
            cout << "Unknown opcode: "
                 << opcode << endl;

            return false;
        }

        if(!status)
        {
            cout << "Program terminated at PC = "
                 << PC << endl;

            return false;
        }

        PC++;
    }

    cout << "Error: HLT instruction not found!\n";

    return false;
}

