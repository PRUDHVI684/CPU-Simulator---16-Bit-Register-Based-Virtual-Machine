
#ifndef REGISTER_H
#define REGISTER_H

#include <iostream>
#include <string>
#include <cstdint>

using namespace std;

class Register
{
private:
    uint16_t AX, BX, CX, DX;

public:
    Register();

    bool setRegister(string name, uint16_t value);

    bool getRegister(string name, uint16_t &value);

    void display();
};

#endif
s