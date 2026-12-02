#include "../src/BombActivate.hpp"

typedef int (*BombActivationFunction)();
extern "C" BombActivationFunction __stdcall BombActivateProbe()
{
    return &ActivateBombState;
}
