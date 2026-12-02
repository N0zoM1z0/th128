#include "../src/PlayerOptionOrbit.hpp"
typedef void (th128::PlayerOptionOrbitPoint::*OrbitPolarMethod)(float, float);
extern "C" OrbitPolarMethod __stdcall PlayerOptionOrbitProbe(
    th128::PlayerOptionOrbitState *a, th128::PlayerOptionOrbitState *b)
{
    a->UpdateOrbit();
    b->UpdateOrbit();
    return &th128::PlayerOptionOrbitPoint::SetPolar;
}
