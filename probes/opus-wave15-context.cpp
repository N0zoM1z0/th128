#include "../src/OpusWave15.hpp"

extern "C" int __stdcall OpusWave15Probe(th128::Ow15Angle *a, th128::Ow15Angle *b, float f, float g) {
    using namespace th128;
    Ow15Angle x(f);
    Ow15Angle y(g);
    Ow15Angle s = *a + f;
    Ow15Angle t = *b + g;
    Ow15Angle u = *a / f;
    Ow15Angle v = *b / g;
    *a += *b;
    *b += x;
    Ow15Angle w = *a - *b;
    Ow15Angle z = y - t;
    int r = ((Ow15Faller *)a)->ApplyGravity() + ((Ow15Faller *)b)->ApplyGravity();
    return r + (int)(x.value + y.value + s.value + t.value + u.value + v.value + w.value + z.value);
}
