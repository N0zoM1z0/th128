#include "LaserBeamFrame.hpp"

#include "AngleMath.hpp"
#include "CleanBatchM.hpp"
#include "EnemyFrame.hpp"
#include "EngineWave1B.hpp"
#include "LaserBeamBlock.hpp"
#include "LowFpuWaveB.hpp"
#include "ReplayInitBatch.hpp"
#include "SoundManager.hpp"
#include <math.h>

namespace th128 {
struct LaserBeamBoss {
    unsigned char unknown0000[0x11FC];
    ZunVec3 position;                           // +0x11FC
};
struct LaserBeamEnemyMgr {
    unsigned char unknown00[0x5C];
    LaserBeamBoss *boss;                        // +0x5C
};
// Spell card bonus state, lowered while the beam touches the player.
struct LaserBeamCard {
    unsigned char unknown00[0x7C];
    unsigned int flags;                         // +0x7C
    int bonus;                                  // +0x80
    int initialBonus;                           // +0x84

    __forceinline void AddBonus(int delta)
    {
        initialBonus += delta;
        if (initialBonus < 10)
            initialBonus = 10;
        if (delta < 0)
            flags |= 0x100;
    }
};
} // namespace th128

extern th128::LaserBeamEnemyMgr *g_LaserBeamEnemyMgr;   // 0x004B8948
extern th128::LaserBeamCard *g_LaserBeamCard;           // 0x004B8934

namespace th128 {
namespace {
inline void MoveBeamOrigin(ZunVec3 &origin, const ZunVec3 &step)
{
    origin.x += step.x;
    origin.y = (float)(origin.y + step.y);
    origin.z += step.z;
}

__forceinline void ScaleBeamVelocity(ZunVec3 &step, const ZunVec3 &velocity)
{
    step.x = velocity.x * g_LfbTimeScale;
    step.y = velocity.y * g_LfbTimeScale;
    step.z = velocity.z * g_LfbTimeScale;
}
} // namespace

// 0x00432260
int LaserBeamFrame::Update()
{
    angle = AddAngles(angle, spin * g_LfbTimeScale);
    ZunVec3 &origin = position;
    if (followBoss) {
        LaserBeamBoss *const boss = g_LaserBeamEnemyMgr->boss;
        if (boss != 0)
            origin = boss->position;
    }
    // The polar updates below reuse this vector and replace only X/Y.
    ZunVec3 step;
    ScaleBeamVelocity(step, velocity);
    MoveBeamOrigin(origin, step);

    const int &frame = timer.current;
    if (frame == shrinkTime)
        targetWidth = 0.0f;
    if (width < targetWidth) {
        width = (float)(width + 4.0);
        if (targetWidth <= width)
            width = targetWidth;
    } else if (width > targetWidth) {
        width = (float)(width - 4.0);
        if (width <= targetWidth) {
            width = targetWidth;
            if (targetWidth <= 0.0f) {
                finished = 1;
                return 0;
            }
        }
    }

    if (cachedWidth != width) {
        cachedWidth = width;
        for (int i = 0; i < (int)width; ++i) {
            const double half = width * 0.5;
            offsets[i] = (float)((1.0f - sinf(acosf((float)((half - i) / half)))) * width * 0.5);
        }
    }

    ZunVec3 center = origin;
    step.SetPolarXY(NormalizeAngle((float)(angle + 1.5707963705062866)),
        (float)(width * 0.5 - 0.5));
    center.x = center.x + step.x;
    center.y = center.y + step.y;
    center.z = center.z + step.z;
    step.SetPolarXY(NormalizeAngle(angle), startDistance);
    center.x = center.x + step.x;
    center.y = center.y + step.y;
    center.z = center.z + step.z;
    step.SetPolarXY(NormalizeAngle((float)(angle - 1.5707963705062866)), 1.0f);

    int hits = 0;
    float ray = 0.0f;
    ZunVec3 direction;
    direction.SetPolarXY(NormalizeAngle(angle), 1.0f);
    if (0.0 < width) {
        EnemyFramePlayer *const player = g_EnemyFramePlayer;
        const Ew1bVec2 *const target = reinterpret_cast<const Ew1bVec2 *>(&player->position);
        int i = 0;
        do {
            // Reuse the blocker distances for the player intersection outputs.
            float farDistance = offsets[i];
            const ZunVec3 along = {direction.x * farDistance, direction.y * farDistance,
                direction.z * farDistance};
            const ZunVec3 moved = {along.x + center.x, along.y + center.y, along.z + center.z};
            const ZunVec3 start = moved;
            float nearDistance = LaserBeamObjectLimit(&start, angle);
            farDistance = LaserBeamEnemyLimit(&start, angle);
            if (farDistance < nearDistance)
                nearDistance = farDistance;
            if (nearDistance >= 9999.0f) {
                if (lengths[i] < length)
                    lengths[i] = (float)(lengths[i] + 320.0);
            } else {
                lengths[i] = nearDistance;
                if (nearDistance < 0.0f)
                    lengths[i] = 0.0f;
            }
            if (Ew1bRayCircleIntersect(reinterpret_cast<const Ew1bVec2 *>(&start), target,
                    &nearDistance, &farDistance, angle, 6.0f) != 0) {
                if (nearDistance < lengths[i] && farDistance >= 0.0f) {
                    ++hits;
                    lengths[i] = nearDistance;
                    if (nearDistance < 0.0f)
                        lengths[i] = 0.0f;
                }
            }
            center.x = center.x + step.x;
            center.y = center.y + step.y;
            center.z = center.z + step.z;
            ++i;
            ray = (float)(ray + 1.0);
        } while (ray < width);

        if (hits != 0) {
            EnemyFramePlayer *const current = g_EnemyFramePlayer;
            if (current->protectionTimer.current == 0 && (current->flags & 2) == 0) {
                g_SoundManager.PlaySfxWithPan(0x4B, player->position.x);
                CbmAddPower(-5 * hits);
                if (g_RibGameState.fieldA4 < 0) {
                    g_RibGameState.fieldA4 = 0;
                    g_RibGameState.fieldA8 = 0;
                }
                g_LaserBeamCard->AddBonus(-20 * hits);
                EnemyFramePlayer *const drained = g_EnemyFramePlayer;
                drained->flags |= 8;
                ++*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(drained) + 0x43A90);
            }
        }
    }
    return 0;
}
} // namespace th128
