#include "../src/OpusWave16.hpp"

extern unsigned int g_GameFlags;
unsigned int *g_Ow16ProbeFlagsAddress = &g_GameFlags;
extern void *g_Ow16Escape;

extern "C" float __stdcall OpusWave16Probe(Rng *a, Rng *b, int n) {
    using namespace th128;
    unsigned int value = a->GetU32() + b->GetU16() + a->GetU16();
    float f = a->GetFloat() + a->GetFloat(1.0f) + b->GetFloatSigned() + a->GetAngle() + b->GetFloat() + (float)value;
    value += Ow16RandBelow(a, n) + Ow16RandBelow(&g_Ow16Rng, n + 1);
    f += Ow16RandAngle() + Ow16RandAngle();
    value += Ow16RandomizeSpin(a, (Ow16Spinner *)a, n) + Ow16RandomizeSpin(b, (Ow16Spinner *)b, n);
    g_Ow16Escape = (void *)&Ow16RandomizeSpin;
    return f + (float)value;
}
