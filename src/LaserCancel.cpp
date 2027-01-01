#include "LaserSampling.hpp"

#include "AngleMath.hpp"
#include "AnmHelpers.hpp"
#include "AnmManager.hpp"
#include "CardActivityViews.hpp"

namespace th128 {
namespace {
__forceinline void ResolveEffect(AnmId &effect)
{
    if (g_AnmManager->GetVmById(effect) == 0)
        effect.id = 0;
}

__forceinline EnemyWorldAnimationResource *CancelResource()
{
    return reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource);
}

__forceinline EnemyWorldAnimationResource *LaserResource()
{
    return reinterpret_cast<EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4);
}
}

// Fills the line laser that replaces a stretch the cancel left alone; `skipped`
// counts the 16-unit samples before it.
__forceinline void LaserInfiniteCancel::FillRemainder(EnemyLaserLinePacket &shot,
    const ZunVec3 &origin, const ZunVec3 &step, float skipped)
{
    ZunVec3 offset;
    ScaleVector(&offset, step, skipped);
    ZunVec3 start;
    SumVectors(&start, origin, offset);
    reinterpret_cast<ZunVec3 &>(shot.start) = start;
    shot.type = type;
    shot.color = color;
    shot.speed = 8.0f;
    shot.angle = angle;
    shot.value340 = width;
    shot.flags = (shot.flags & ~1u) | ((spawnFlags >> 1) & 1u);
    shot.sound = -1;
    shot.field374 = -1;
    shot.shooterZ = (float)(fullLength - skipped * 16.0);
    shot.distance = 0.0f;
}

// 0x0042DBA0: the box version tests in the box's own frame and picks the effect
// family from the laser's shape.
int LaserInfiniteCancel::CancelInBox(const ZunVec3 *center, const ZunVec3 *extent,
    float boxAngle, int, int skipProtected)
{
    int samples = 0;
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    const ZunVec3 origin = position;
    float along = 8.0f;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    ZunVec3 delta;
    DifferenceVector(&delta, position, *center);
    ZunVec3 boxPoint = delta;
    RotateXY(boxPoint, -boxAngle);

    ZunVec3 boxStep;
    boxStep.SetPolarXY(NormalizeAngle(angle - boxAngle), 8.0f);
    boxStep.z = 0.0f;
    ZunVec3 half;
    HalfVector(&half, *extent);
    AddVector(boxPoint, boxStep);
    SumVectors(&boxStep, boxStep, boxStep);

    ZunVec3 step;
    step.SetPolarXY(angle, 8.0f);
    step.z = 0.0f;
    ZunVec3 initial;
    SumVectors(&initial, position, step);
    ZunVec3 point = initial;
    point.z = 0.0f;
    SumVectors(&step, step, step);

    if (16.0 <= length) {
        do {
            if (!(boxPoint.x < -half.x || boxPoint.x > half.x ||
                    boxPoint.y < -half.y || boxPoint.y > half.y)) {
                ++hits;
                canceled[samples] = 1;
                if (shape < 17 || shape == 29 || shape == 34)
                    ResolveEffect(CancelResource()->Create(23, color * 2 + 0x151,
                        reinterpret_cast<const CoreFloat3 *>(&point)));
                else if (shape < 26 || shape == 30)
                    ResolveEffect(CancelResource()->Create(23, color * 2 + 0x171,
                        reinterpret_cast<const CoreFloat3 *>(&point)));
                else if (shape < 28)
                    AnmHelpers::ResolveVmIdPtr(&CancelResource()->Create(23, color * 2 + 0x181,
                        reinterpret_cast<const CoreFloat3 *>(&point)));
            }
            ++samples;
            AddVector(point, step);
            AddVector(boxPoint, boxStep);
            along = (float)(along + 16.0);
        } while (along + 8.0 <= length);
    }

    if (hits != 0) {
        int cursor = 0;
        while (cursor < samples && canceled[cursor])
            ++cursor;
        if (cursor != 0)
            length = 0.0f;
        else {
            int kept = 0;
            while (cursor < samples && !canceled[cursor]) {
                ++cursor;
                ++kept;
            }
            if (cursor < samples)
                length = (float)(kept * 16.0);
        }

        while (cursor < samples) {
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor >= samples)
                break;
            int count = 0;
            const int first = cursor;
            while (cursor < samples && !canceled[cursor]) {
                ++cursor;
                ++count;
            }

            EnemyLaserLinePacket shot;
            memset(&shot, 0, sizeof(shot));
            shot.shooterX = (float)(count * 16.0);
            shot.shooterY = shot.shooterX;
            FillRemainder(shot, origin, step, (float)first);
            SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &shot);
        }
    }
    return hits;
}

// 0x0042E670
int LaserInfiniteCancel::CancelInCircle(const ZunVec3 *center, float radius, int,
    int skipProtected)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    int samples = 0;
    float along = 8.0f;
    const ZunVec3 origin = position;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    ZunVec3 step;
    step.z = 0.0f;
    step.SetPolarXY(angle, 8.0f);
    ZunVec3 initial;
    SumVectors(&initial, position, step);
    ZunVec3 point = initial;
    point.z = 0.0f;
    SumVectors(&step, step, step);
    radius *= radius;

    if (16.0 < length) {
        do {
            const float distance = DistanceSquaredXY(*center, point);
            if (!(distance > radius)) {
                ++hits;
                canceled[samples] = 1;
                if (InPlayfield(point))
                    LaserResource()->Create(23, color * 2 + 4,
                        reinterpret_cast<const CoreFloat3 *>(&point));
            }
            ++samples;
            AddVector(point, step);
            along = (float)(along + 16.0);
        } while (along + 8.0 < length);
    }

    if (hits != 0) {
        int cursor = 0;
        while (cursor < samples && canceled[cursor])
            ++cursor;
        if (cursor != 0)
            length = 0.0f;
        else {
            int kept = 0;
            while (cursor < samples && !canceled[cursor]) {
                ++cursor;
                ++kept;
            }
            if (cursor < samples)
                length = (float)(kept * 16.0);
        }

        while (cursor < samples) {
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor >= samples)
                break;
            int count = 0;
            const int first = cursor;
            while (cursor < samples && !canceled[cursor]) {
                ++cursor;
                ++count;
            }

            ZunVec3 offset;
            const float skipped = (float)first;
            ScaleVector(&offset, step, skipped);
            ZunVec3 start;
            SumVectors(&start, origin, offset);
            if (InPlayfield(start)) {
                EnemyLaserLinePacket shot;
                memset(&shot, 0, sizeof(shot));
                reinterpret_cast<ZunVec3 &>(shot.start) = start;
                shot.shooterX = (float)(count * 16.0);
                shot.shooterY = shot.shooterX;
                shot.type = type;
                shot.color = color;
                shot.speed = 8.0f;
                shot.angle = angle;
                shot.value340 = width;
                shot.shooterZ = (float)(fullLength - skipped * 16.0);
                SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &shot);
            }
        }
    }
    return hits;
}

// 0x0042CD90: the line laser keeps its first surviving stretch in place.
int LaserLineCancel::CancelInCircle(const ZunVec3 *center, float radius, int,
    int skipProtected)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    int samples = 0;
    float along = 8.0f;
    const ZunVec3 origin = position;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    ZunVec3 step;
    step.z = 0.0f;
    step.SetPolarXY(angle, 8.0f);
    ZunVec3 initial;
    SumVectors(&initial, position, step);
    ZunVec3 point = initial;
    point.z = 0.0f;
    SumVectors(&step, step, step);
    radius *= radius;

    if (16.0 <= length) {
        do {
            const float distance = DistanceSquaredXY(*center, point);
            if (!(distance > radius)) {
                canceled[samples] = 1;
                ++hits;
                LaserResource()->Create(23, shot.color * 2 + 4,
                    reinterpret_cast<const CoreFloat3 *>(&point));
            }
            ++samples;
            AddVector(point, step);
            along = (float)(along + 16.0);
        } while (along + 8.0 <= length);
    }

    if (hits != 0) {
        if (hits >= samples)
            finished = 1;
        else {
            int cursor = 0;
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor != 0) {
                ZunVec3 offset;
                const float leading = (float)cursor;
                ScaleVector(&offset, step, leading);
                SumVectors(&position, position, offset);
                const float left = (float)(length - leading * 16.0);
                length = left;
                if (length > 24.0f) {
                    shot.shooterY = length;
                    trimmed = (float)(leading * 16.0);
                } else {
                    finished = 1;
                    return hits;
                }
            }
            int kept = 0;
            while (cursor < samples && !canceled[cursor]) {
                ++cursor;
                ++kept;
            }
            if (cursor < samples) {
                shot.shooterY = (float)(shot.shooterY - (length - kept * 16.0));
                length = (float)(kept * 16.0);
                if (length < 24.0f)
                    finished = 1;
                while (cursor < samples) {
                    while (cursor < samples && canceled[cursor])
                        ++cursor;
                    if (cursor >= samples)
                        break;
                    int count = 0;
                    const int first = cursor;
                    while (cursor < samples && !canceled[cursor]) {
                        ++cursor;
                        ++count;
                    }
                    EnemyLaserLinePacket piece = shot;
                    piece.shooterX = (float)(count * 16.0);
                    piece.shooterY = piece.shooterX;
                    if (piece.shooterY > 24.0f) {
                        ZunVec3 offset;
                        offset.x = step.x * (float)first;
                        offset.y = step.y * (float)first;
                        offset.z = step.z * (float)first;
                        ZunVec3 start;
                        SumVectors(&start, origin, offset);
                        reinterpret_cast<ZunVec3 &>(piece.start) = start;
                        SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &piece);
                    }
                }
            }
        }
    }
    return hits;
}


__forceinline void PublishLeadingOffset(ZunVec3 &position, const float &x, const float &y, const float &z)
{
    position.x = x + position.x;
    position.y = y + position.y;
    position.z = z + position.z;
}

// Drops the canceled samples in front of the line; false when too little is left.
__forceinline bool LaserLineCancel::CutLeading(const ZunVec3 &step, float leading)
{
    ZunVec3 offset;
    ScaleVector(&offset, step, leading);
    PublishLeadingOffset(position, offset.x, offset.y, offset.z);
    const float left = (float)(length - leading * 16.0);
    length = left;
    if (length > 24.0f) {
        shot.shooterY = length;
        trimmed = (float)(leading * 16.0);
        return true;
    }
    finished = 1;
    return false;
}

struct LineSampleAxisPair {
    double first;
    double halfStep;

    __forceinline LineSampleAxisPair(const float &half, const float &origin)
        : first(half), halfStep(half) {
        first += origin;
    }
};

inline void InitializeLineSamples(ZunVec3 &point, ZunVec3 &step,
    const float &worldX, const float &worldY, const float &worldZ)
{
    // Keep each translated coordinate and its original half-step separate.
    ZunVec3 initial;
    const LineSampleAxisPair x(step.x, worldX);
    initial.x = static_cast<float>(x.first);
    const LineSampleAxisPair y(step.y, worldY);
    initial.y = static_cast<float>(y.first);
    initial.z = step.z + worldZ;
    point = initial;
    point.z = 0.0f;
    step.x = (float)(x.halfStep + x.halfStep);
    step.y = (float)(y.halfStep + y.halfStep);
    step.z += step.z;
}

// 0x0042C180: cut the line at the samples a rotated box covers.
int LaserLineCancel::CancelInBox(const ZunVec3 *center, const ZunVec3 *extent,
    float boxAngle, int, int skipProtected)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    int hits = 0;
    int samples = 0;
    ZunVec3 origin;
    // Save the original coordinate words for the replacement segments.
    memcpy(&origin, &position, sizeof(origin));
    float along = 8.0f;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    ZunVec3 delta;
    DifferenceVector(&delta, position, *center);
    ZunVec3 boxPoint = delta;
    RotateXY(boxPoint, -boxAngle);

    ZunVec3 boxStep;
    boxStep.SetPolarXY(NormalizeAngle(angle - boxAngle), 8.0f);
    boxStep.z = 0.0f;
    ZunVec3 half;
    HalfVector(&half, *extent);
    AddVector(boxPoint, boxStep);
    SumVectors(&boxStep, boxStep, boxStep);

    ZunVec3 step;
    step.SetPolarXY(angle, 8.0f);
    step.z = 0.0f;
    ZunVec3 point;
    InitializeLineSamples(point, step, position.x, position.y, position.z);

    if (16.0 <= length) {
        do {
            if (!(boxPoint.x < -half.x || boxPoint.x > half.x ||
                    boxPoint.y < -half.y || boxPoint.y > half.y)) {
                ++hits;
                canceled[samples] = 1;
                if (shape < 17 || shape == 29 || shape == 34)
                    ResolveEffect(CancelResource()->Create(23, shot.color * 2 + 0x151,
                        reinterpret_cast<const CoreFloat3 *>(&point)));
                else if (shape < 26 || shape == 30)
                    ResolveEffect(CancelResource()->Create(23, shot.color * 2 + 0x171,
                        reinterpret_cast<const CoreFloat3 *>(&point)));
                else if (shape < 28)
                    AnmHelpers::ResolveVmIdPtr(&CancelResource()->Create(23, shot.color * 2 + 0x181,
                        reinterpret_cast<const CoreFloat3 *>(&point)));
            }
            ++samples;
            AddVector(point, step);
            AddVector(boxPoint, boxStep);
            along = (float)(along + 16.0);
        } while (along + 8.0 <= length);
    }

    if (hits != 0) {
        if (hits >= samples) {
            finished = 1;
            return hits;
        } else {
            int cursor = 0;
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor != 0) {
                if (!CutLeading(step, (float)cursor))
                    return hits;
            }
            int kept = 0;
            while (cursor < samples && !canceled[cursor]) {
                ++cursor;
                ++kept;
            }
            if (cursor < samples) {
                shot.shooterY = (float)(shot.shooterY - (length - kept * 16.0));
                length = (float)(kept * 16.0);
                if (length < 24.0f)
                    finished = 1;
                while (cursor < samples) {
                    while (cursor < samples && canceled[cursor])
                        ++cursor;
                    if (cursor >= samples)
                        break;
                    int count = 0;
                    const int first = cursor;
                    while (cursor < samples && !canceled[cursor]) {
                        ++cursor;
                        ++count;
                    }
                    EnemyLaserLinePacket piece = shot;
                    piece.shooterX = (float)(count * 16.0);
                    piece.shooterY = piece.shooterX;
                    if (piece.shooterY > 24.0f) {
                        ZunVec3 offset;
                        offset.x = step.x * (float)first;
                        offset.y = step.y * (float)first;
                        offset.z = step.z * (float)first;
                        ZunVec3 start;
                        SumVectors(&start, origin, offset);
                        reinterpret_cast<ZunVec3 &>(piece.start) = start;
                        SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &piece);
                    }
                }
            }
        }
    }
    return hits;
}

} // namespace th128
