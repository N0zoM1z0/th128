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
namespace {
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
}
}

extern th128::LaserBeamEnemyMgr *g_LaserBeamEnemyMgr;   // 0x004B8948
extern th128::LaserBeamCard *g_LaserBeamCard;           // 0x004B8934

namespace th128 {
// 0x00432260
int LaserBeamFrame::Update()
{
    angle = AddAngles(angle, spin * g_LfbTimeScale);
    if (followBoss) {
        LaserBeamBoss *const boss = g_LaserBeamEnemyMgr->boss;
        if (boss != 0)
            position = boss->position;
    }
    const ZunVec3 step = {velocity.x * g_LfbTimeScale, velocity.y * g_LfbTimeScale,
        velocity.z * g_LfbTimeScale};
    position.x = position.x + step.x;
    position.y = position.y + step.y;
    position.z = position.z + step.z;

    if (timer.current == shrinkTime)
        targetWidth = 0.0f;
    if (targetWidth > width) {
        width = (float)(width + 4.0);
        if (targetWidth <= width)
            width = targetWidth;
    } else if (targetWidth < width) {
        width = (float)(width - 4.0);
        if (!(targetWidth < width)) {
            width = targetWidth;
            if (!(0.0f < targetWidth)) {
                finished = 1;
                return 0;
            }
        }
    }

    if (width != cachedWidth) {
        cachedWidth = width;
        for (int i = 0; i < (int)width; ++i) {
            const double half = width * 0.5;
            offsets[i] = (float)((1.0f - sinf(acosf((float)((half - i) / half)))) * width * 0.5);
        }
    }

    ZunVec3 center = position;
    ZunVec3 side;
    side.SetPolarXY(NormalizeAngle((float)(angle + 1.5707963705062866)),
        (float)(width * 0.5 - 0.5));
    center.x = center.x + side.x;
    center.y = center.y + side.y;
    center.z = center.z + side.z;
    side.SetPolarXY(NormalizeAngle(angle), startDistance);
    center.x = center.x + side.x;
    center.y = center.y + side.y;
    center.z = center.z + side.z;
    ZunVec3 step2;
    step2.SetPolarXY(NormalizeAngle((float)(angle - 1.5707963705062866)), 1.0f);

    int hits = 0;
    float ray = 0.0f;
    ZunVec3 direction;
    direction.SetPolarXY(NormalizeAngle(angle), 1.0f);
    if (width > 0.0f) {
        EnemyFramePlayer *const player = g_EnemyFramePlayer;
        const Ew1bVec2 *const target = reinterpret_cast<const Ew1bVec2 *>(&player->position);
        int i = 0;
        do {
            const float offset = offsets[i];
            const ZunVec3 along = {direction.x * offset, direction.y * offset,
                direction.z * offset};
            const ZunVec3 moved = {along.x + center.x, along.y + center.y, along.z + center.z};
            const ZunVec3 start = moved;
            float limit = LaserBeamObjectLimit(&start, angle);
            const float enemyLimit = LaserBeamEnemyLimit(&start, angle);
            if (limit > enemyLimit)
                limit = enemyLimit;
            if (limit >= 9999.0f) {
                if (length > lengths[i])
                    lengths[i] = (float)(lengths[i] + 320.0);
            } else {
                lengths[i] = limit;
                if (limit < 0.0f)
                    lengths[i] = 0.0f;
            }
            float entry, exit;
            if (Ew1bRayCircleIntersect(reinterpret_cast<const Ew1bVec2 *>(&start), target,
                    &entry, &exit, angle, 6.0f) != 0) {
                if (lengths[i] > entry && exit >= 0.0f) {
                    ++hits;
                    lengths[i] = entry;
                    if (entry < 0.0f)
                        lengths[i] = 0.0f;
                }
            }
            center.x = center.x + step2.x;
            center.y = center.y + step2.y;
            center.z = center.z + step2.z;
            ++i;
            ray = (float)(ray + 1.0);
        } while (width > ray);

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
}
