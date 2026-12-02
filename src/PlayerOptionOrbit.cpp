#include "PlayerOptionOrbit.hpp"
#include "AngleMath.hpp"
#include <math.h>
namespace th128 {
void PlayerOptionOrbitPoint::SetPolar(float angle, float radius)
{
    x = (float)(cos((double)angle) * (double)radius);
    y = (float)(sin((double)angle) * (double)radius);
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
    PlayerOptionOrbitPoint point;
    point.SetPolar(angle, orbit[player->focused].radius);
    position.x = g_PlayerOptionOrbit->position.x - (int)(point.x * -128.0);
    position.y = g_PlayerOptionOrbit->position.y - (int)(point.y * -128.0);
}
}
