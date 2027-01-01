#include "LaserReflect.hpp"

#include "AngleMath.hpp"
#include "GeometryHits.hpp"
#include "LaserSampling.hpp"
#include "OpusWave20.hpp"
#include "SoundManager.hpp"

namespace th128 {
static __forceinline void TranslateReflectionEnd(ZunVec3 &point, const ZunVec3 &origin)
{
    point.x = origin.x + point.x;
    point.y = origin.y + point.y;
    point.z = 0.0f;
}

// 0x0042B2E0: once the far end leaves the field, a mirrored laser starts where
// the beam crosses each wall it is allowed to bounce off.
int LaserReflect::Reflect()
{
    ZunVec3 end;
    end.SetPolarXY(angle, length);
    TranslateReflectionEnd(end, position);
    if (reinterpret_cast<LmVec3 &>(end).IsOutsidePlayfield(0.0f, 0.0f)) {
        int bounced = 0;
        if ((walls & 1) != 0 && end.y < 0.0f) {
            if ((walls & 0x10) == 0) {
                IntersectSegments(-256.0f, 0.0f, 256.0f, 0.0f, end.x, end.y, position.x, position.y,
                    &shot.start.x, &shot.start.y);
                shot.start.z = 0.0f;
                shot.angle = -angle;
                shot.speed = bounceSpeed;
                shot.distance = 0.0f;
                SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &shot);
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
                SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &shot);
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
                SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &shot);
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
                SpawnLaser<Ow20LaserThreeVm>(g_GlwLaserMgr, &shot);
            }
            bounced = 1;
        }
        if (bounced != 0) {
            commands &= ~0x40U;
            if (shot.field374 >= 0)
                g_SoundManager.PlaySfx(shot.field374);
            return 1;
        }
    }
    return 0;
}
} // namespace th128
