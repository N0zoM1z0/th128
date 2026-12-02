#include "../src/BombGridReset.hpp"
typedef int (*BombResetFunction)();
extern "C" BombResetFunction __stdcall BombGridResetProbe()
{
    return &ResetBombTrackedObjects;
}
