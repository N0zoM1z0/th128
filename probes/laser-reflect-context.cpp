// The bounce slot is reached through the line laser vtable.
#include "../src/LaserReflect.hpp"

extern "C" int __stdcall LaserReflectProbe(int)
{
    th128::LaserReflect *laser = new th128::LaserReflect;
    return laser->Reflect();
}
