    
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Register.cpp"
#include "Memory.cpp"
#include "Processor.cpp"
#include "StringUtils.cpp"

#include "Processor.h"
#include "StringUtils.h"


using namespace std;


int main()
{
    ifstream fin("instructions.txt");

    if(!fin.is_open())
    {
        cout << "Error: Cannot open instructions.txt\n";
        return 1;
    }

    string instructions[100];

    int count = 0;

    bool HLT_found = false;

    string line;

    // Read instructions from file
    while(getline(fin, line))
    {
        // Remove inline comments
        size_t comment = line.find(';');

        if(comment != string::npos)
            line = line.substr(0, comment);

        // Remove leading and trailing spaces
        line = StringUtils::trim(line);

        // Skip empty lines
        if(line.empty())
            continue;

        // Check array capacity
        if(count >= 100)
        {
            cout << "Error: Maximum 100 instructions allowed!\n";
            fin.close();
            return 1;
        }

        instructions[count] = line;

        count++;

        // Check for HLT
        stringstream ss(line);

        string opcode;

        ss >> opcode;

        opcode = StringUtils::toUpper(opcode);

        if(opcode == "HLT")
        {
            HLT_found = true;
            break;
        }
    }

    fin.close();

    if(count == 0)
    {
        cout << "Error: No instructions found!\n";
        return 1;
    }

    if(!HLT_found)
    {
        cout << "HLT instruction not found!\n";
        return 1;
    }

    cout << "Instructions loaded successfully!\n";

    Processor cpu;

    if(!cpu.executeProgram(instructions, count))
    {
        cout << "\nProgram execution failed!\n";
        return 1;
    }

    return 0;
}

