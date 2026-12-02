#include "../src/BombAdvance.hpp"
#include "../src/BombGridReset.hpp"
typedef int (__stdcall *BombAdvanceFunction)(BombState *);
typedef int (*BombResetFunction)();
extern "C" void __stdcall BombAdvanceProbe(BombAdvanceFunction *advance, BombResetFunction *reset)
{
    *advance = &AdvanceBombEffect;
    *reset = &ResetBombTrackedObjects;
}
