#include "PlayerOptionOrbit.hpp"
#include "AngleMath.hpp"
#include <math.h>
namespace th128 {
inline void PlayerOptionOrbitState::PlaceAroundPlayer(float angle, float radius)
{
    PlayerOptionOrbitPoint3 point;
    point.SetPolar(angle, radius);
    position.x = g_PlayerOptionOrbit->position.x - (int)(point.x * -128.0);
    position.y = g_PlayerOptionOrbit->position.y - (int)(point.y * -128.0);
}

void PlayerOptionOrbitState::UpdateOrbit()
{
    PlayerOptionOrbitOwner *player = g_PlayerOptionOrbit;
    if (index == 0 && player->focused == 0 &&
        (fabsf(player->motion.x) > 0.001f || fabsf(player->motion.y) > 0.001f))
    {
        float targetAngle = atan2f(player->direction.y, player->direction.x);
        if (fabsf(NormalizeAngle(ShortestAngleDifference(targetAngle, player->optionAngle))) <
            (double)(3.1415927f / 16.0f))
        {
            player->optionAngle = targetAngle;
        }
        else
        {
            float delta = NormalizeAngle(ShortestAngleDifference(targetAngle, player->optionAngle));
            if (fabsf(delta) < (double)(3.1415927f / 4.0f))
                player->optionAngle = NormalizeAngle(player->optionAngle + NormalizeAngle((float)(delta / 3.0)));
            else
                player->optionAngle = NormalizeAngle(player->optionAngle + NormalizeAngle((float)(delta / 5.0)));
        }
    }
    float angle = NormalizeAngle(player->optionAngle + orbit[player->focused].angle);
    heading = angle;
    PlaceAroundPlayer(angle, orbit[player->focused].radius);
}
void PlayerOptionOrbitState::UpdateWrappedOrbit()
{
    float radius;
    if (g_PlayerOptionOrbit->focused == 0)
        radius = 64.0f;
    else
        radius = 24.0f;
    PlaceAroundPlayer(heading, radius);
    heading = NormalizeAngle((float)((double)heading + (double)(3.1415927f / 30.0f)));
    if (position.x < -204 * 128)
    {
        wrapFlags |= 1u;
        needsReset = 1;
        position.x += 408 * 128;
    }
    else if (position.x > 204 * 128)
    {
        needsReset = 1;
        position.x -= 408 * 128;
        wrapFlags |= 1u;
    }
    else
    {
        if ((wrapFlags & 1u) != 0)
            needsReset = 1;
        wrapFlags &= ~1u;
    }
}
}
