
#include "Memory.h"

Memory::Memory()
{
    for(int i = 0; i < 65536; i++)
    {
        memory[i] = 0;
    }
}

bool Memory::write(int address, int value)
{
    if(address < 0 || address >= 65536)
        return false;

    if(value < 0 || value > 65535)
        return false;

    memory[address] = value;

    return true;
}

bool Memory::read(int address, int &value)
{
    if(address < 0 || address >= 65536)
        return false;

    value = memory[address];

    return true;
}

void Memory::displayFirst16()
{
    cout << "\n----- FIRST 16 MEMORY LOCATIONS -----\n";

    for(int i = 0; i < 16; i++)
    {
        cout << "Memory[" << i << "] = "
             << memory[i] << endl;
    }
}

