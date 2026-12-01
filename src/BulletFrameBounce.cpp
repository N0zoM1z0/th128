#include "BulletFrame.hpp"
#include "OpusWave07.hpp"
#include "SoundManager.hpp"
namespace th128 {
struct BulletPolarVelocity {
    float x, y;
    void SetPolar(float angle, float radius);
};
namespace {
inline bool IsOutsidePlayfield(const ZunVec3 &point, float radius) {
    return point.x + radius <= -192.0 || point.x - radius >= 192.0 ||
        point.y + radius <= 0.0 || point.y - radius >= 448.0;
}
}
int BulletFrameOwner::ReflectBottomWall() {
    if (position.y >= 448.0) {
        if (!(bounceMask & 0x10U)) {
            heading = -heading;
            position.y = (float)(448.0 - position.y + 448.0);
        }
        return 1;
    }
    return 0;
}
int BulletFrameOwner::StepExFlag40() {
    if (!IsOutsidePlayfield(position, 0.0f))
        return 0;
    int reflected = 0;
    if ((bounceMask & 1U) && position.y < 0.0f) {
        if (!(bounceMask & 0x10U)) {
            heading = -heading;
            position.y = -position.y;
        }
        reflected = 1;
    }
    if ((bounceMask & 2U) && ReflectBottomWall()) reflected = 1;
    if ((bounceMask & 8U) && reinterpret_cast<Ow7Bullet *>(this)->ReflectRightWall())
        reflected = 1;
    if ((bounceMask & 4U) && reinterpret_cast<Ow7Bullet *>(this)->ReflectLeftWall())
        reflected = 1;
    if (bounceSpeed > -990.0) speed = bounceSpeed;
    reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, speed);
    if (reflected) {
        ++bounceCount;
        if (exSound >= 0) g_SoundManager.PlaySfx(exSound);
    }
    if (bounceCount >= bounceLimit) {
        exFlags &= ~0x40U;
        return 1;
    }
    return 0;
}
}
