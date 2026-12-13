
#include "Register.h"

Register::Register()
{
    AX = 0;
    BX = 0;
    CX = 0;
    DX = 0;
}

bool Register::setRegister(string name, uint16_t value)
{
    if(name == "AX")
        AX = value;

    else if(name == "BX")
        BX = value;

    else if(name == "CX")
        CX = value;

    else if(name == "DX")
        DX = value;

    else
        return false;

    return true;
}

bool Register::getRegister(string name, uint16_t &value)
{
    if(name == "AX")
        value = AX;

    else if(name == "BX")
        value = BX;

    else if(name == "CX")
        value = CX;

    else if(name == "DX")
        value = DX;

    else
        return false;

    return true;
}

void Register::display()
{
    cout << "\n----- REGISTER STATUS -----\n";

    cout << "AX = " << AX << endl;
    cout << "BX = " << BX << endl;
    cout << "CX = " << CX << endl;
    cout << "DX = " << DX << endl;
}

