#include "LaserReflect.hpp"

#include "AngleMath.hpp"
#include "GeometryHits.hpp"
#include "GuiLaserWave.hpp"
#include "LaserMotherHelpers.hpp"
#include "OpusWave20.hpp"
#include "SoundManager.hpp"

namespace th128 {
namespace {
__forceinline void SpawnReflection(EnemyLaserLinePacket &shot)
{
    GlwLaserMgr *const manager = g_GlwLaserMgr;
    if (manager->count5d4 < 256) {
        ++manager->nextId5d8;
        if (manager->nextId5d8 < 0x10000)
            manager->nextId5d8 = 0x10000;
        LfbLaserBase *const piece = new Ow20LaserThreeVm();
        piece->subs[0].id = manager->nextId5d8;
        LfbLaserBase *const tail = reinterpret_cast<LfbLaserBase *>(manager->tail5d0);
        piece->prev04 = tail;
        tail->next08 = piece;
        ++manager->count5d4;
        manager->tail5d0 = reinterpret_cast<GlwLaserBase *>(piece);
        piece->Slot03(&shot);
    }
}
}

// 0x0042B2E0: once the far end leaves the field, a mirrored laser starts where
// the beam crosses each wall it is allowed to bounce off.
int LaserReflect::Reflect()
{
    ZunVec3 end;
    end.SetPolarXY(angle, length);
    end.x = position.x + end.x;
    end.y = position.y + end.y;
    end.z = 0.0f;
    if (!reinterpret_cast<LmVec3 &>(end).IsOutsidePlayfield(0.0f, 0.0f))
        return 0;

    int bounced = 0;
    if ((walls & 1) != 0 && end.y < 0.0f) {
        if ((walls & 0x10) == 0) {
            IntersectSegments(-256.0f, 0.0f, 256.0f, 0.0f, end.x, end.y, position.x, position.y,
                &shot.start.x, &shot.start.y);
            shot.start.z = 0.0f;
            shot.angle = -angle;
            shot.speed = bounceSpeed;
            shot.distance = 0.0f;
            SpawnReflection(shot);
        }
        bounced = 1;
    }
    if ((walls & 2) != 0 && end.y > 448.0) {
        if ((walls & 0x10) == 0) {
            IntersectSegments(-256.0f, 448.0f, 256.0f, 448.0f, end.x, end.y, position.x,
                position.y, &shot.start.x, &shot.start.y);
            shot.start.z = 0.0f;
            shot.angle = -angle;
            shot.speed = bounceSpeed;
            shot.distance = 0.0f;
            SpawnReflection(shot);
        }
        bounced = 1;
    }
    if ((walls & 4) != 0 && end.x < -192.0f) {
        if ((walls & 0x10) == 0) {
            IntersectSegments(-192.0f, -192.0f, -192.0f, 640.0f, end.x, end.y, position.x,
                position.y, &shot.start.x, &shot.start.y);
            shot.start.z = 0.0f;
            shot.angle = NormalizeAngle((float)(-angle - 3.1415927410125732));
            shot.speed = bounceSpeed;
            shot.distance = 0.0f;
            SpawnReflection(shot);
        }
        bounced = 1;
    }
    if ((walls & 8) != 0 && end.x > 192.0f) {
        if ((walls & 0x10) == 0) {
            IntersectSegments(192.0f, -192.0f, 192.0f, 640.0f, end.x, end.y, position.x,
                position.y, &shot.start.x, &shot.start.y);
            shot.start.z = 0.0f;
            shot.angle = NormalizeAngle((float)(-angle - 3.1415927410125732));
            shot.speed = bounceSpeed;
            shot.distance = 0.0f;
            SpawnReflection(shot);
        }
        bounced = 1;
    }
    if (bounced == 0)
        return 0;

    commands &= ~0x40U;
    if (shot.field374 >= 0)
        g_SoundManager.PlaySfx(shot.field374);
    return 1;
}
}
