
#ifndef MEMORY_H
#define MEMORY_H

#include <iostream>

using namespace std;

class Memory
{
private:
    int memory[65536];

public:
    Memory();

    bool write(int address, int value);

    bool read(int address, int &value);

    void displayFirst16();
};

#endif
