#include "../src/PlayerOptionOrbit.hpp"
typedef void (th128::PlayerOptionOrbitPoint::*OrbitPolarMethod)(float, float);
extern "C" OrbitPolarMethod __stdcall PlayerOptionPolarProbe()
{
    return &th128::PlayerOptionOrbitPoint::SetPolar;
}
