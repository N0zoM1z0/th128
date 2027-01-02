#include "LaserFreezeCount.hpp"

#include "AngleMath.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "EngineWave1B.hpp"
#include "LaserMotherHelpers.hpp"
#include "LaserSampling.hpp"

#include <math.h>
#include <string.h>

namespace th128 {
struct FreezeBoss {
    unsigned char unknown0000[0x11FC];
    float x;                                    // +0x11FC
    float y;                                    // +0x1200
    unsigned char unknown1204[0x12A8 - 0x1204];
    AnmId animation;                            // +0x12A8
};

struct FreezeEnemyMgr {
    unsigned char unknown00[0x5C];
    FreezeBoss *boss;                           // +0x5C
};
}

extern th128::FreezeEnemyMgr *g_FreezeEnemyMgr;         // 0x004B8948

namespace th128 {
namespace {
// AnmManager::GetVmById, which this owner carries in line.
__forceinline AnmVm *FindVm(AnmId id)
{
    if (id.id == 0)
        return 0;
    for (AnmVmListNode *node = g_AnmManager->worldVms; node != 0; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    for (AnmVmListNode *node = g_AnmManager->uiVms; node != 0; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    return 0;
}

__forceinline AnmFileEntry *BossSprite()
{
    FreezeBoss *const boss = g_FreezeEnemyMgr->boss;
    AnmVm *const vm = FindVm(boss->animation);
    if (vm == 0)
        boss->animation.id = 0;
    return vm->anmFileEntry;
}

__forceinline void TouchBoss(const ZunVec3 &point, int *bossTouched)
{
    if (Ew1bCircleIntersectsRotatedRect(g_FreezeEnemyMgr->boss->x, g_FreezeEnemyMgr->boss->y,
            (float)(BossSprite()->spriteWidth * 0.75), (float)(BossSprite()->spriteHeight * 0.75),
            0.0f, point.x, point.y, 8.0f))
        *bossTouched = 1;
}
}

namespace {
__forceinline AnmFileEntry *CurveBossSprite(FreezeEnemyMgr &enemies)
{
    FreezeBoss *const boss = enemies.boss;
    AnmVm *const vm = FindVm(boss->animation);
    if (vm == 0)
        boss->animation.id = 0;
    return vm->anmFileEntry;
}
}

// 0x00431800
int LaserCurveFreeze::CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected, int *bossTouched)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    const LaserCurveSample *sample = samples;
    int i = 0;
    if (sampleCount > 0) {
        FreezeEnemyMgr *enemies = g_FreezeEnemyMgr;
        do {
            const ZunVec3 point = sample->position;
            if (*bossTouched == 0) {
                // Each extent resolves the boss sprite separately. Refresh
                // the manager for the position after those two lookups.
                const AnmFileEntry *height = CurveBossSprite(*enemies);
                const AnmFileEntry *width = CurveBossSprite(*enemies);
                enemies = g_FreezeEnemyMgr;
                FreezeBoss *const boss = enemies->boss;
                if (Ew1bCircleIntersectsRotatedRect(boss->x, boss->y,
                        (float)(width->spriteWidth * 0.75), (float)(height->spriteHeight * 0.75),
                        0.0f, point.x, point.y, 8.0f))
                    *bossTouched = 1;
            }
            if (Ew1bPointInRotatedRect(center->x, center->y, extent->x, extent->y, boxAngle,
                    point.x, point.y)) {
                ++hits;
                int value = 15;
                if (speed >= 12.0f)
                    value = 45;
                else if (speed >= 4.0f && speed < 12.0f)
                    value = (int)(((speed - 4.0) * 0.125 * 2.0 + 1.0) * 15.0);
                if (width >= 96.0f)
                    value = (int)(value + 3.0 + 1.0);
                else if (width >= 16.0f && width < 96.0f)
                    value = (int)((width - 16.0) / 80.0 * 3.0 + value + 1.0);
                g_LmLaserMgr->flags5F8 += value;
            }
        } while ((++sample, ++i, i < sampleCount));
    }
    return hits;
}

// The line and infinite slots walk the laser in 16-unit steps and test the
// samples in the box's own frame.
// 0x0042C870
int LaserLineFreeze::CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected, int *bossTouched)
{
    int samples = 0;
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    float along = 8.0f;
    unsigned char inside[256];

    ZunVec3 delta;
    DifferenceVector(&delta, position, *center);
    ZunVec3 boxPoint = delta;
    RotateXY(boxPoint, boxAngle);

    ZunVec3 boxStep;
    boxStep.SetPolarXY(NormalizeAngle((angle + boxAngle)), 8.0f);
    boxStep.z = 0.0f;
    ZunVec3 half;
    HalfVector(&half, *extent);
    AddVector(boxPoint, boxStep);
    SumVectors(&boxStep, boxStep, boxStep);

    ZunVec3 step;
    step.SetPolarXY(angle, 8.0f);
    step.z = 0.0f;
    ZunVec3 point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    ZunVec3 initial;
    SumVectors(&initial, position, step);
    point = initial;
    SumVectors(&step, step, step);

    if (16.0 <= length) {
        do {
            if (*bossTouched == 0 && g_FreezeEnemyMgr->boss != 0)
                TouchBoss(point, bossTouched);
            if (!(boxPoint.x < -half.x || boxPoint.x > half.x ||
                    boxPoint.y < -half.y || boxPoint.y > half.y)) {
                ++hits;
                inside[samples] = 1;
                int value = 15;
                if (speed >= 12.0f)
                    value = 45;
                else if (speed >= 4.0f && speed < 12.0f)
                    value = (int)(((speed - 4.0) * 0.125 * 2.0 + 1.0) * 15.0);
                if (width >= 96.0f)
                    value = (int)(value + 3.0 + 1.0);
                else if (width >= 16.0f && width < 96.0f)
                    value = (int)((width - 16.0) / 80.0 * 3.0 + value + 1.0);
                g_LmLaserMgr->flags5F8 += value;
            }
            ++samples;
            AddVector(point, step);
            AddVector(boxPoint, boxStep);
            along = (float)(along + 16.0);
        } while (along + 8.0 <= length);
    }
    return hits;
}

// 0x0042E200
int LaserInfiniteFreeze::CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected, int *bossTouched)
{
    int samples = 0;
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    float along = 8.0f;
    unsigned char inside[256];

    ZunVec3 delta;
    DifferenceVector(&delta, position, *center);
    ZunVec3 boxPoint = delta;
    RotateXY(boxPoint, boxAngle);

    ZunVec3 boxStep;
    boxStep.SetPolarXY(NormalizeAngle(angle + boxAngle), 8.0f);
    boxStep.z = 0.0f;
    ZunVec3 half;
    HalfVector(&half, *extent);
    AddVector(boxPoint, boxStep);

    ZunVec3 step;
    step.SetPolarXY(angle, 8.0f);
    step.z = 0.0f;
    ZunVec3 point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    ZunVec3 initial;
    SumVectors(&initial, position, step);
    point = initial;
    SumVectors(&step, step, step);

    if (16.0 <= length) {
        do {
            if (*bossTouched == 0)
                TouchBoss(point, bossTouched);
            if (!(boxPoint.x < -half.x || boxPoint.x > half.x ||
                    boxPoint.y < -half.y || boxPoint.y > half.y)) {
                ++hits;
                inside[samples] = 1;
                int value = 18;
                if (width >= 96.0f)
                    value = 22;
                else if (width >= 16.0f && width < 96.0f)
                    value = (int)((width - 16.0) / 80.0 * 3.0 + 18.0 + 1.0);
                g_LmLaserMgr->flags5F8 += value;
            }
            ++samples;
            AddVector(point, step);
            AddVector(boxPoint, boxStep);
            along = (float)(along + 16.0);
        } while (along + 8.0 <= length);
    }
    return hits;
}
}
