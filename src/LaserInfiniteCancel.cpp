#include "LaserFreezeCount.hpp"

#include "EnemyDeath.hpp"
#include "GuiLaserWave.hpp"
#include "LaserMotherHelpers.hpp"

#include <string.h>

namespace th128 {
namespace {
__forceinline bool OnPlayfield(ZunVec3 &point)
{
    return !reinterpret_cast<LmVec3 &>(point).IsOutsidePlayfield(32.0f, 32.0f);
}

__forceinline void SpawnLinePiece(EnemyLaserLinePacket &shot)
{
    GlwLaserMgr *const manager = g_GlwLaserMgr;
    int &laserCount = manager->count5d4;
    if (laserCount < 256) {
        ++manager->nextId5d8;
        int &id = manager->nextId5d8;
        if (id < 0x10000)
            id = 0x10000;
        LfbLaserBase *const piece = new Ow20LaserThreeVm();
        piece->subs[0].id = id;
        LfbLaserBase *const tail = reinterpret_cast<LfbLaserBase *>(manager->tail5d0);
        piece->prev04 = tail;
        tail->next08 = piece;
        ++laserCount;
        manager->tail5d0 = reinterpret_cast<GlwLaserBase *>(piece);
        piece->Slot03(&shot);
    }
}
}

// 0x0042E670
int LaserInfiniteCancel::CancelInCircle(const ZunVec3 *center, float radius, int,
    int skipProtected)
{
    if (skipProtected != 0 && protectedFrames != 0)
        return 0;

    const ZunVec3 origin = position;
    float along = 8.0f;
    int hits = 0;
    int samples = 0;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    ZunVec3 step;
    step.z = 0.0f;
    step.SetPolarXY(angle, 8.0f);
    ZunVec3 point;
    point.x = step.x + position.x;
    point.y = step.y + position.y;
    point.z = step.z + position.z;
    point.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    radius *= radius;

    if (16.0 < length) {
        do {
            const float distance = (center->x - point.x) * (center->x - point.x)
                + (center->y - point.y) * (center->y - point.y);
            if (!(radius < distance)) {
                ++hits;
                canceled[samples] = 1;
                if (OnPlayfield(point)) {
                    reinterpret_cast<EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
                        23, color * 2 + 4, reinterpret_cast<const CoreFloat3 *>(&point));
                }
            }
            ++samples;
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            along = (float)(along + 16.0);
        } while (along + 8.0 < length);

        if (hits != 0) {
            int cursor = 0;
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor != 0) {
                length = 0.0f;
            } else {
                int kept = 0;
                while (cursor < samples && !canceled[cursor]) {
                    ++cursor;
                    ++kept;
                }
                if (cursor >= samples)
                    return hits;
                length = (float)(kept * 16.0);
            }

            while (cursor < samples) {
                while (cursor < samples && canceled[cursor])
                    ++cursor;
                if (cursor >= samples)
                    break;
                const int first = cursor;
                int count = 0;
                while (cursor < samples && !canceled[cursor]) {
                    ++cursor;
                    ++count;
                }

                const float start = (float)first;
                const ZunVec3 offset = {step.x * start, step.y * start, step.z * start};
                ZunVec3 spawn;
                spawn.x = origin.x + offset.x;
                spawn.y = origin.y + offset.y;
                spawn.z = origin.z + offset.z;
                if (OnPlayfield(spawn)) {
                    EnemyLaserLinePacket shot;
                    memset(&shot, 0, sizeof(shot));
                    memcpy(&shot.start, &spawn, sizeof(spawn));
                    shot.shooterX = (float)(count * 16.0);
                    shot.shooterY = shot.shooterX;
                    shot.shooterZ = (float)(fullLength - first * 16.0);
                    shot.value340 = width;
                    shot.speed = 8.0f;
                    shot.angle = angle;
                    shot.type = type;
                    shot.color = color;
                    SpawnLinePiece(shot);
                }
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

    const ZunVec3 origin = position;
    float along = 8.0f;
    int hits = 0;
    int samples = 0;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    ZunVec3 step;
    step.z = 0.0f;
    step.SetPolarXY(angle, 8.0f);
    ZunVec3 point;
    point.x = step.x + position.x;
    point.y = step.y + position.y;
    point.z = step.z + position.z;
    point.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    radius *= radius;

    if (16.0 <= length) {
        do {
            const float distance = (center->x - point.x) * (center->x - point.x)
                + (center->y - point.y) * (center->y - point.y);
            if (!(radius < distance)) {
                canceled[samples] = 1;
                ++hits;
                reinterpret_cast<EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
                    23, shot.color * 2 + 4, reinterpret_cast<const CoreFloat3 *>(&point));
            }
            ++samples;
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            along = (float)(along + 16.0);
        } while (along + 8.0 <= length);

        if (hits != 0) {
            if (hits >= samples) {
                finished = 1;
                return hits;
            }

            int cursor = 0;
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor != 0) {
                const float first = (float)cursor;
                const ZunVec3 offset = {step.x * first, step.y * first, step.z * first};
                position += offset;
                const double lost = first * 16.0;
                length = (float)(length - lost);
                if (length > 24.0f) {
                    shot.shooterY = length;
                    trimmed = (float)lost;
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
                const double keptLength = kept * 16.0;
                shot.shooterY = (float)(shot.shooterY - (length - keptLength));
                length = (float)keptLength;
                if (length < 24.0f)
                    finished = 1;

                while (cursor < samples) {
                    while (cursor < samples && canceled[cursor])
                        ++cursor;
                    if (cursor >= samples)
                        break;
                    const int first = cursor;
                    int count = 0;
                    while (cursor < samples && !canceled[cursor]) {
                        ++cursor;
                        ++count;
                    }

                    EnemyLaserLinePacket piece = shot;
                    piece.shooterX = (float)(count * 16.0);
                    piece.shooterY = piece.shooterX;
                    if (piece.shooterX > 24.0f) {
                        const float start = (float)first;
                        const ZunVec3 offset = {step.x * start, step.y * start, step.z * start};
                        ZunVec3 spawn;
                        spawn.x = origin.x + offset.x;
                        spawn.y = origin.y + offset.y;
                        spawn.z = origin.z + offset.z;
                        memcpy(&piece.start, &spawn, sizeof(spawn));
                        SpawnLinePiece(piece);
                    }
                }
            }
        }
    }
    return hits;
}
}
