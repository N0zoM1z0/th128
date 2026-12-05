#include "EnemyExtension.hpp"
#include <math.h>

namespace th128
{

// Keep the caller's standard thiscall boundary. The original callee uses
// FSINCOS; this natural C++ implementation is not a byte match for that leaf.
void EnemyShooterPosition::SetPolar(float angle, float distance)
{
    x = (float)(cos((double)angle) * distance);
    y = (float)(sin((double)angle) * distance);
}

} // namespace th128
