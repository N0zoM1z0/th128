#include "BulletFrame.hpp"
#include "BulletLaunchViews.hpp"
#include "AnmVectorInterpolation.hpp"
#include "InterpBatch1.hpp"
#include <math.h>

namespace th128 {
namespace {
struct BulletReturnState {
    unsigned char unknown0000[0xF9C];
    ZunTimer timer;                         // +0F9C
    float speed;                            // +0FB0
    unsigned char unknown0FB4[0xFC4 - 0xFB4];
    ZunVec3 position;                       // +0FC4
    int duration;                           // +0FD0
    unsigned char unknown0FD4[0x1108 - 0xFD4];
    AnmVmVectorTransition path;             // +1108
};

inline IbVec3 Subtract(const ZunVec3 &a, const ZunVec3 &b) {
    return IbVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}
}

// Ex flag 0x20000: fly along the interpolated path, then leave it with the
// stored position and speed.
int BulletFrameOwner::StepExFlag20000()
{
    BulletReturnState &state = *reinterpret_cast<BulletReturnState *>(this);
    if (state.timer.current >= state.duration) {
        const float finalSpeed = state.speed;
        exFlags &= ~0x20000U;
        speed = finalSpeed;
        position = state.position;
        reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, finalSpeed);
        velocity.z = 0.0f;
        return 1;
    }
    if (state.timer.current == 0)
        *reinterpret_cast<ZunVec3 *>(state.path.values) = position;
    const ZunVec3 previous = position;
    ZunVec3 next;
    const IbVec3 delta = Subtract(*reinterpret_cast<const ZunVec3 *>(InterpolateVector(&state.path, &next.x)),
        previous);
    velocity = reinterpret_cast<const ZunVec3 &>(delta);
    if (fabsf(velocity.x) > 0.0001f || fabsf(velocity.y) > 0.0001f)
        heading = atan2f(velocity.y, velocity.x);
    velocity.z = 0.0f;
    state.timer.Increment();
    return 0;
}
}
