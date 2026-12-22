#include "LaserFreezeCount.hpp"

#include "AngleMath.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "EngineWave1B.hpp"
#include "LaserMotherHelpers.hpp"

#include <math.h>
#include <string.h>

namespace th128 {
namespace {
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

__forceinline AnmVm *BossAnimation()
{
    FreezeBoss *const boss = g_FreezeEnemyMgr->boss;
    AnmVm *const vm = FindVm(boss->animation);
    if (vm == 0)
        boss->animation.id = 0;
    return vm;
}

__forceinline void TouchBoss(const ZunVec3 &point, int *bossTouched)
{
    if (*bossTouched == 0 && g_FreezeEnemyMgr->boss != 0) {
        if (Ew1bCircleIntersectsRotatedRect(g_FreezeEnemyMgr->boss->x, g_FreezeEnemyMgr->boss->y,
                (float)(BossAnimation()->anmFileEntry->spriteWidth * 0.75),
                (float)(BossAnimation()->anmFileEntry->spriteHeight * 0.75),
                0.0f, point.x, point.y, 8.0f))
            *bossTouched = 1;
    }
}

// Faster and wider lasers are worth more.
__forceinline void AddSpeedScore(const float &speed, const float &width)
{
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

__forceinline void AddWidthScore(const float &width)
{
    int value = 18;
    if (width >= 96.0f)
        value = 22;
    else if (width >= 16.0f && width < 96.0f)
        value = (int)((width - 16.0) / 80.0 * 3.0 + 18.0 + 1.0);
    g_LmLaserMgr->flags5F8 += value;
}
}

// 0x00431800
int LaserCurveFreeze::CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected, int *bossTouched)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    const LaserCurveSample *sample = samples;
    int hits = 0;
    for (int i = 0; i < sampleCount; ++i, ++sample) {
        const ZunVec3 point = sample->position;
        TouchBoss(point, bossTouched);
        if (Ew1bPointInRotatedRect(center->x, center->y, extent->x, extent->y, boxAngle,
                point.x, point.y)) {
            ++hits;
            AddSpeedScore(speed, width);
        }
    }
    return hits;
}

// The line and infinite slots walk the laser in 16-unit steps and test the
// samples in the box's own frame.
#define LASER_COUNT_ALONG_LENGTH(SCORE)                                                        \
    if (skipProtected != 0 && protectedFrames != 0)                                            \
        return 0;                                                                              \
                                                                                               \
    float along = 8.0f;                                                                        \
    int hits = 0;                                                                              \
    int samples = 0;                                                                           \
    unsigned char inside[256];                                                                 \
                                                                                               \
    const float dx = position.x - center->x;                                                   \
    const float dy = position.y - center->y;                                                   \
    const float sine = sinf(boxAngle);                                                         \
    const float cosine = cosf(boxAngle);                                                       \
    const float rotatedX = dx * cosine - dy * sine;                                            \
    ZunVec3 boxPoint;                                                                          \
    boxPoint.y = dx * sine + dy * cosine;                                                      \
    boxPoint.x = rotatedX;                                                                     \
                                                                                               \
    ZunVec3 boxStep;                                                                           \
    boxStep.SetPolarXY(NormalizeAngle(angle + boxAngle), 8.0f);                                \
    boxStep.z = 0.0f;                                                                          \
    const float halfX = (float)(extent->x * 0.5);                                              \
    const float halfY = (float)(extent->y * 0.5);                                              \
    boxPoint.x = boxStep.x + boxPoint.x;                                                       \
    boxPoint.y = boxStep.y + boxPoint.y;                                                       \
    const float halfStepZ = boxStep.z;                                                         \
    boxStep += boxStep;                                                                        \
                                                                                               \
    ZunVec3 step;                                                                              \
    step.SetPolarXY(angle, 8.0f);                                                              \
    const ZunVec3 first = {step.x + position.x, step.y + position.y,                           \
        (float)(position.z + 0.0)};                                                            \
    ZunVec3 point = first;                                                                     \
    step.x += step.x;                                                                          \
    step.y += step.y;                                                                          \
    step.z = halfStepZ + halfStepZ;                                                            \
                                                                                               \
    if (16.0 <= length) {                                                                      \
        do {                                                                                   \
            TouchBoss(point, bossTouched);                                                     \
            if (!(boxPoint.x < -halfX || boxPoint.x > halfX ||                                 \
                    boxPoint.y < -halfY || boxPoint.y > halfY)) {                              \
                ++hits;                                                                        \
                inside[samples] = 1;                                                           \
                SCORE;                                                                         \
            }                                                                                  \
            ++samples;                                                                         \
            point.x += step.x;                                                                 \
            point.y += step.y;                                                                 \
            point.z += step.z;                                                                 \
            boxPoint.x += boxStep.x;                                                           \
            boxPoint.y += boxStep.y;                                                           \
            along = (float)(along + 16.0);                                                     \
        } while (along + 8.0 <= length);                                                       \
    }                                                                                          \
    return hits;

// 0x0042C870
int LaserLineFreeze::CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected, int *bossTouched)
{
    LASER_COUNT_ALONG_LENGTH(AddSpeedScore(speed, width))
}

// 0x0042E200
int LaserInfiniteFreeze::CountInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected, int *bossTouched)
{
    LASER_COUNT_ALONG_LENGTH(AddWidthScore(width))
}
}
