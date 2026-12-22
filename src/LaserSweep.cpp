#include "EnemyFrame.hpp"
#include "EngineWave1B.hpp"
#include "AngleMath.hpp"
#include "LaserSweep.hpp"
#include "ZunMath.hpp"

#include <math.h>

namespace th128 {
// 0x0043C8F0: the overlap test of EnemyFramePlayer::CollideBox without the
// invulnerability checks or the hit: 1 on a direct overlap, 2 on a graze.
int __stdcall LaserSweepOverlap(const CoreFloat3 *position, float angle, float width,
    float length)
{
    EnemyFramePlayer *const player = g_EnemyFramePlayer;
    const float dx = player->position.x - position->x;
    const float dy = player->position.y - position->y;
    const float negativeAngle = -angle;
    const float sine = (float)sin((double)negativeAngle);
    const float cosine = (float)cos((double)negativeAngle);
    const float rotatedY = (float)((double)cosine * dy + (double)dx * sine);
    const float rotatedX = (float)((double)cosine * dx - (double)sine * dy);
    const float outerX = (float)((double)player->extentX * 16.0);
    const float outerY = (float)((double)player->extentY * 16.0);
    const float minX = (float)((double)rotatedX - outerX);
    const float minY = (float)((double)rotatedY - outerY);
    const float maxX = (float)((double)rotatedX + outerX);
    const float maxY = (float)((double)rotatedY + outerY);
    if (minX > length) return 0;
    const double halfWidth = (double)width * 0.5;
    if (minY > halfWidth) return 0;
    if (maxX < 0.0f) return 0;
    const double negativeHalfWidth = -halfWidth;
    if (maxY < negativeHalfWidth) return 0;
    const float innerMinX = rotatedX - player->extentX;
    const float innerMinY = rotatedY - player->extentY;
    const float innerMaxX = rotatedX + player->extentX;
    const float innerMaxY = rotatedY + player->extentY;
    if (innerMinX > length) return 2;
    if (innerMinY > halfWidth) return 2;
    if (innerMaxX < 0.0f) return 2;
    if (innerMaxY < negativeHalfWidth) return 2;
    return 1;
}

// 0x0042EF60, unreferenced: aim every live infinite laser against the source's
// turn and highlight the ones that have caught the player.
int __stdcall LaserSweepUpdate(const LaserSweepSource *source)
{
    LaserSweepMgr *const manager = g_LaserSweepMgr;
    for (LaserSweepNode *laser = manager->First(); laser != 0;
            laser = g_LaserSweepMgr->Next()) {
        if (laser->type != 1 || laser->state != 3)
            continue;

        ZunVec3 point;
        point.SetPolarXY(laser->angle, (float)(laser->length / 10.0));
        point.x = laser->position.x + point.x;
        point.y = laser->position.y + point.y;
        point.z = laser->position.z + point.z;
        laser->aim = NormalizeAngle(laser->aim - source->turn);

        if (LaserSweepOverlap(reinterpret_cast<const CoreFloat3 *>(&point), laser->angle, 5.0f,
                    laser->length) == 1 ||
                (laser->timerCurrent >= laser->lineFrames - 60 && laser->state == 3)) {
            laser->beamColor = 0xFFFF4040U;
            laser->beamFlags = (laser->beamFlags & ~0x20000U) | 0x10000U;
        } else {
            laser->beamFlags &= ~0x30000U;
            laser->unknown934 = 0;
            const float difference = ShortestAngleDifference(laser->aim, laser->angle);
            laser->angle = (float)((fabsf(difference) < 0.04908738657832146
                ? difference : difference * (double)0.1f) + laser->angle);
            laser->angle = NormalizeAngle(laser->angle);
        }
    }
    return 0;
}
}
