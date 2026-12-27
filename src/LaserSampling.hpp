#pragma once

#include "EnemyDeath.hpp"
#include "GuiLaserWave.hpp"
#include "LaserFreezeCount.hpp"
#include "LaserMotherHelpers.hpp"

#include <math.h>
#include <string.h>

// Vector steps shared by the laser slots that walk a beam in 16-unit samples.
namespace th128 {
inline ZunVec3 *SumVectors(ZunVec3 *out, const ZunVec3 &left, const ZunVec3 &right)
{
    out->x = left.x + right.x;
    out->y = left.y + right.y;
    out->z = left.z + right.z;
    return out;
}

inline ZunVec3 *ScaleVector(ZunVec3 *out, const ZunVec3 &value, float scale)
{
    out->x = value.x * scale;
    out->y = value.y * scale;
    out->z = value.z * scale;
    return out;
}

inline void AddVector(ZunVec3 &value, const ZunVec3 &offset)
{
    value.x += offset.x;
    value.y += offset.y;
    value.z += offset.z;
}

inline void DifferenceVector(ZunVec3 *out, const ZunVec3 &left, const ZunVec3 &right)
{
    out->x = left.x - right.x;
    out->y = left.y - right.y;
    out->z = left.z - right.z;
}

inline void HalfVector(ZunVec3 *out, const ZunVec3 &value)
{
    out->x = (float)(value.x * 0.5);
    out->y = (float)(value.y * 0.5);
    out->z = (float)(value.z * 0.5);
}

inline void RotateXY(ZunVec3 &point, float angle)
{
    const float sine = sinf(angle);
    const float cosine = cosf(angle);
    const float x = point.x * cosine - point.y * sine;
    point.y = point.x * sine + point.y * cosine;
    point.x = x;
}

__forceinline float DistanceSquaredXY(const ZunVec3 &left, const ZunVec3 &right)
{
    return (left.x - right.x) * (left.x - right.x) +
        (left.y - right.y) * (left.y - right.y);
}

// Ordered rejection: an unordered coordinate counts as visible.
__forceinline bool InPlayfield(const ZunVec3 &point)
{
    return !((double)point.x + 32.0 <= -192.0 || (double)point.x - 32.0 >= 192.0 ||
        (double)point.y + 32.0 <= 0.0 || (double)point.y - 32.0 >= 448.0);
}

// The line branch of the laser manager's spawner, which the cancel and bounce
// slots carry in line.
inline void AppendLaser(GlwLaserMgr *manager, LfbLaserBase *laser)
{
    LfbLaserBase *const tail = reinterpret_cast<LfbLaserBase *>(manager->tail5d0);
    laser->prev04 = tail;
    tail->next08 = laser;
    ++manager->count5d4;
    manager->tail5d0 = reinterpret_cast<GlwLaserBase *>(laser);
}

template <class Laser>
__forceinline int SpawnLaser(GlwLaserMgr *manager, const void *packet)
{
    if (manager->count5d4 >= 256)
        return 0;
    ++manager->nextId5d8;
    if (manager->nextId5d8 < 0x10000)
        manager->nextId5d8 = 0x10000;
    LfbLaserBase *const laser = new Laser();
    laser->subs[0].id = manager->nextId5d8;
    AppendLaser(manager, laser);
    laser->Slot03(packet);
    return manager->nextId5d8;
}
}
