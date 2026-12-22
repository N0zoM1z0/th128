#include "LaserFreezeCount.hpp"

#include "EnemyDeath.hpp"
#include "LaserMotherHelpers.hpp"

#include <string.h>

namespace th128 {
namespace {
__forceinline void SpawnCancelEffect(int color, const ZunVec3 &point)
{
    reinterpret_cast<EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
        23, color * 2 + 4, reinterpret_cast<const CoreFloat3 *>(&point));
}
}

// Keep a single run: drop the canceled head, or else the head up to the first
// canceled run.
#define LASER_KEEP_ONE_RUN()                                                                   \
    if (hits >= i) {                                                                           \
        finished = 1;                                                                          \
    } else {                                                                                   \
        int first = 0;                                                                         \
        while (first < i && canceled[first])                                                   \
            ++first;                                                                           \
        if (first != 0) {                                                                      \
            for (int j = 0; j < sampleCount - first; ++j)                                      \
                samples[j] = samples[first + j];                                               \
            sampleCount -= first;                                                              \
        } else {                                                                               \
            int kept = 0;                                                                      \
            while (first < i && !canceled[first]) {                                            \
                ++first;                                                                       \
                ++kept;                                                                        \
            }                                                                                  \
            if (first < i && kept != 0) {                                                      \
                while (first < i && canceled[first])                                           \
                    ++first;                                                                   \
                if (first >= i) {                                                              \
                    sampleCount = kept;                                                        \
                } else {                                                                       \
                    for (int j = 0; j < sampleCount - first; ++j)                              \
                        samples[j] = samples[first + j];                                       \
                    sampleCount -= first;                                                      \
                }                                                                              \
            }                                                                                  \
        }                                                                                      \
    }

// 0x00431AF0
int LaserCurveCancel::CancelInCircle(const ZunVec3 *center, float radius, int,
    int skipProtected)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));
    const LaserCurveSample *sample = samples;
    radius *= radius;

    int i;
    for (i = 0; i < sampleCount; ++i, ++sample) {
        const ZunVec3 point = sample->position;
        const float distance = (center->x - point.x) * (center->x - point.x)
            + (center->y - point.y) * (center->y - point.y);
        if (distance <= radius) {
            ++hits;
            canceled[i] = 1;
            if (i % 3 == 0)
                SpawnCancelEffect(color, point);
        }
    }

    if (hits != 0) {
        LASER_KEEP_ONE_RUN()
    }
    return hits;
}
}
