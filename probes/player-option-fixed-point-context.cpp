#include "PlayerOptionFixedPoint.hpp"

extern "C" void __stdcall PlayerOptionFixedPointProbe(const th128::PlayerOptionFloatPosition *position,
    th128::PlayerOptionFixedPosition *out)
{
    th128::ToFixedOptionPosition(*out, *position);
}
