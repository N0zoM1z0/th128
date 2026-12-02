#include "../src/PlayerOptionOrbit.hpp"
typedef void (th128::PlayerOptionOrbitPoint::*OrbitPolarMethod)(float, float);
extern "C" OrbitPolarMethod __stdcall PlayerOptionWrapProbe(
    th128::PlayerOptionOrbitState *a, th128::PlayerOptionOrbitState *b,
    th128::PlayerOptionOrbitState *c, th128::PlayerOptionOrbitState *d)
{
    a->UpdateOrbit();
    b->UpdateOrbit();
    c->UpdateWrappedOrbit();
    d->UpdateWrappedOrbit();
    return &th128::PlayerOptionOrbitPoint::SetPolar;
}
