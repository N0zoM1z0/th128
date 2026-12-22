#include "LaserFreezeCount.hpp"

#include "AnmManager.hpp"
#include "CardActivityViews.hpp"
#include "EnemyDeath.hpp"
#include "EngineWave1B.hpp"
#include "GuiLaserWave.hpp"
#include "LaserMotherHelpers.hpp"

#include <stdlib.h>
#include <string.h>

namespace th128 {
namespace {
__forceinline void SpawnCancelEffect(int color, const ZunVec3 &point)
{
    reinterpret_cast<EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
        23, color * 2 + 4, reinterpret_cast<const CoreFloat3 *>(&point));
}

__forceinline void SpawnBoxCancelEffect(int color, const ZunVec3 &point)
{
    AnmId *const effect = &reinterpret_cast<EnemyWorldAnimationResource *>(
        g_CardEffectResources->resource)->Create(23, color * 2 + 0x151,
            reinterpret_cast<const CoreFloat3 *>(&point));
    if (g_AnmManager->GetVmById(*effect) == 0)
        effect->id = 0;
}

// ZunTimer::Add, which the box cancel carries in line.
__forceinline void AdvanceTimer(ZunTimer &timer, float value)
{
    timer.previous = timer.current;
    if (*timer.gameSpeed > (double)0.99f && *timer.gameSpeed < 1.01f) {
        timer.currentF += value;
    } else {
        value *= *timer.gameSpeed;
        value = value + timer.currentF;
        timer.currentF = value;
    }
    timer.current = (int)timer.currentF;
}

// Drop a canceled head and move the laser's clock past it. False when too few
// samples are left to draw.
__forceinline bool DropCanceledHead(LaserCurveCancel *laser, unsigned char *canceled)
{
    int cursor = 0;
    while (cursor < laser->state.curveParameter && canceled[cursor])
        ++cursor;
    if (cursor != 0) {
        for (int j = cursor; j < laser->state.curveParameter; ++j)
            canceled[j - cursor] = canceled[j];
        AdvanceTimer(laser->timer, (float)-cursor);
        laser->state.curveParameter -= cursor;
        if (laser->state.curveParameter < 4)
            return false;
    }
    return true;
}

// Keep the leading run and respawn every later run as a new curve laser.
__forceinline void SplitRuns(LaserCurveCancel *laser, const unsigned char *canceled, int total)
{
    int cursor = 0;
    while (cursor < laser->state.curveParameter && !canceled[cursor])
        ++cursor;
    const int head = cursor;
    GlwLaserMgr *manager = g_GlwLaserMgr;
    while (cursor < laser->state.curveParameter) {
        while (cursor < laser->state.curveParameter && canceled[cursor])
            ++cursor;
        if (cursor >= total)
            break;
        const int first = cursor;
        int count = 0;
        while (cursor < laser->state.curveParameter && !canceled[cursor]) {
            ++cursor;
            ++count;
        }
        if (count >= 4) {
            Ow20CurveState packet = laser->state;
            packet.curveParameter = count;
            packet.unknown34C = reinterpret_cast<int>(&laser->intervals);
            packet.sound = -1;
            *reinterpret_cast<float *>(&packet.unknown350) = laser->timer.currentF - first;

            int &laserCount = manager->count5d4;
            if (laserCount < 256) {
                ++manager->nextId5d8;
                int &id = manager->nextId5d8;
                if (id < 0x10000)
                    id = 0x10000;
                LfbLaserBase *const piece = new Ow20LaserTwoVm();
                piece->subs[0].id = id;
                LfbLaserBase *const tail = reinterpret_cast<LfbLaserBase *>(manager->tail5d0);
                piece->prev04 = tail;
                tail->next08 = piece;
                ++laserCount;
                manager->tail5d0 = reinterpret_cast<GlwLaserBase *>(piece);
                piece->Slot03(&packet);
                manager = g_GlwLaserMgr;
            }
        }
    }
    if (head >= 4)
        laser->state.curveParameter = head;
    else
        laser->finished = 1;
}

// Keep a single run: drop the canceled head, or else the head up to the first
// canceled run.
#define LASER_KEEP_ONE_RUN()                                                               \
    if (hits >= i) {                                                                       \
        finished = 1;                                                                      \
    } else {                                                                               \
        int first = 0;                                                                     \
        while (first < i && canceled[first])                                               \
            ++first;                                                                       \
        if (first != 0) {                                                                  \
            for (int j = 0; j < state.curveParameter - first; ++j)                         \
                samples[j] = samples[first + j];                                           \
            state.curveParameter -= first;                                                 \
        } else {                                                                           \
            int kept = 0;                                                                  \
            while (first < i && !canceled[first]) {                                        \
                ++first;                                                                   \
                ++kept;                                                                    \
            }                                                                              \
            if (first < i && kept != 0) {                                                  \
                while (first < i && canceled[first])                                       \
                    ++first;                                                               \
                if (first >= i) {                                                          \
                    state.curveParameter = kept;                                           \
                } else {                                                                   \
                    for (int j = 0; j < state.curveParameter - first; ++j)                 \
                        samples[j] = samples[first + j];                                   \
                    state.curveParameter -= first;                                         \
                }                                                                          \
            }                                                                              \
        }                                                                                  \
    }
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
    for (i = 0; i < state.curveParameter; ++i, ++sample) {
        const ZunVec3 point = sample->position;
        const float distance = (center->x - point.x) * (center->x - point.x)
            + (center->y - point.y) * (center->y - point.y);
        if (distance <= radius) {
            ++hits;
            canceled[i] = 1;
            if (i % 3 == 0)
                SpawnCancelEffect(state.color, point);
        }
    }

    if (hits != 0) {
        LASER_KEEP_ONE_RUN()
    }
    return hits;
}

// 0x004313D0: the box version moves the laser's clock past a canceled head and
// respawns every run after the first as a new curve laser.
int LaserCurveCancel::CancelInBox(const ZunVec3 *center, const ZunVec3 *extent, float boxAngle,
    int, int skipProtected)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    const int total = state.curveParameter;
    unsigned char *const canceled = static_cast<unsigned char *>(malloc(total));
    memset(canceled, 0, total);

    const LaserCurveSample *sample = samples;
    int i;
    for (i = 0; i < state.curveParameter; ++i, ++sample) {
        const ZunVec3 point = sample->position;
        if (Ew1bPointInRotatedRect(center->x, center->y, extent->x, extent->y, boxAngle,
                point.x, point.y)) {
            ++hits;
            canceled[i] = 1;
            if (i % 3 == 0)
                SpawnBoxCancelEffect(state.color, point);
        }
    }

    if (hits != 0) {
        if (hits >= state.curveParameter || !DropCanceledHead(this, canceled))
            finished = 1;
        else
            SplitRuns(this, canceled, i);
    }
    if (canceled != 0)
        free(canceled);
    return hits;
}
}
