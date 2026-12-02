#include "../src/BombGridReset.hpp"
typedef BombEmission *(BombItemEmitter::*BombEmissionFunction)(const ZunVec3 *, float, float, int, int, int);
extern "C" BombEmissionFunction __stdcall BombEmissionProbe()
{
    return &BombItemEmitter::Emit;
}
