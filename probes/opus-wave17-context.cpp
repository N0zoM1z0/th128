#include "../src/OpusWave17.hpp"

extern unsigned int g_GameFlags;
unsigned int *g_Ow17ProbeFlagsAddress = &g_GameFlags;
float g_TimeScale = 1.0f;
extern void *g_Ow17Escape[2];

extern "C" float __stdcall OpusWave17Probe(Rng *a, Rng *b, th128::Ow17AnmVm *vm) {
    using namespace th128;
    g_Ow17Escape[0] = (void *)&Ow17StartRingEffectRed;
    g_Ow17Escape[1] = (void *)&Ow17StartRingEffectGreen;
    unsigned int value = a->GetU32() + b->GetU16() + a->GetU16();
    float f = a->GetFloat() + a->GetFloat(1.0f) + b->GetFloatSigned() + a->GetAngle() + b->GetFloat() + (float)value;
    value += Ow17StartRingEffectRed(vm, (ZunVec3 *)a) + Ow17StartRingEffectGreen(vm, (ZunVec3 *)b);
    return f + (float)value;
}
