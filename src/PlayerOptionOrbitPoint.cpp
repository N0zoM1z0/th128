#include "PlayerOptionOrbit.hpp"
#include <math.h>
namespace th128 {
void PlayerOptionOrbitPoint::SetPolar(float angle, float radius)
{
    x = (float)(cos((double)angle) * (double)radius);
    y = (float)(sin((double)angle) * (double)radius);
}
}
