#include "BulletLaunchViews.hpp"
#include "AngleMath.hpp"
#include "OpusWave07.hpp"
#include "SoundManager.hpp"

namespace th128 {
namespace {
struct TurnMotion {
    ZunTimer timer;                  // Bullet +0xE34
    float speed, angle;
    unsigned char unknownE50[0x18];
    int duration, maxCount, count, mode, aimMode;
    unsigned char unknownE7C[0x10D8 - 0xE7C];
    ZunVec3 aimPosition;
};
typedef char TurnAimPositionOffset[offsetof(TurnMotion, aimPosition) == 0x10D8 - 0xE34 ? 1 : -1];

inline void ResetTurnTimer(ZunTimer *timer)
{
    timer->Initialize();
    timer->current = 0;
    timer->previous = -1;
    timer->currentF = 0.0f;
}

// The turn owners inline the tick; their target bodies do not call Increment.
inline void TickTurnTimer(ZunTimer *timer)
{
    int nextCurrent = timer->current;
    float *const speed = timer->gameSpeed;
    timer->previous = nextCurrent;
    if (*speed > (double)0.99f && *speed < 1.01f)
    {
        float nextCurrentF = timer->currentF;
        ++nextCurrent;
        nextCurrentF += 1.0f;
        timer->current = nextCurrent;
        timer->currentF = nextCurrentF;
    }
    else
    {
        const float nextCurrentF = *speed + timer->currentF;
        timer->currentF = nextCurrentF;
        timer->current = (int)nextCurrentF;
    }
}
}

int BulletFrameOwner::StepExMode0()
{
    TurnMotion &turn = *reinterpret_cast<TurnMotion *>(unknownE24 + 0x10);
    const int duration = turn.duration;
    float nextSpeed;
    if (turn.timer.current >= duration)
    {
        if (exSound >= 0)
            g_SoundManager.PlaySfx(exSound);
        ++turn.count;
        const float nextHeading = heading + turn.angle;
        if (turn.aimMode == 3)
        {
            heading = nextHeading;
            heading = nextHeading + Ow7AngleFromPointToPlayer(
                reinterpret_cast<const Ow7Vec2 *>(&turn.aimPosition));
        }
        else
        {
            heading = nextHeading;
        }
        speed = turn.speed;
        nextSpeed = speed;
        ResetTurnTimer(&turn.timer);
        if (turn.count >= turn.maxCount)
        {
            reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, nextSpeed);
            exFlags &= ~0x10U;
            return 1;
        }
    }
    else
    {
        nextSpeed = speed - turn.timer.currentF * speed / duration;
    }
    reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, nextSpeed);
    TickTurnTimer(&turn.timer);
    return 0;
}

int BulletFrameOwner::StepExMode1()
{
    TurnMotion &turn = *reinterpret_cast<TurnMotion *>(unknownE24 + 0x10);
    const int duration = turn.duration;
    float nextSpeed;
    if (turn.timer.current >= duration)
    {
        if (exSound >= 0)
            g_SoundManager.PlaySfx(exSound);
        ++turn.count;
        const float nextHeading = turn.angle;
        if (turn.aimMode == 3)
        {
            heading = nextHeading;
            heading = nextHeading + Ow7AngleFromPointToPlayer(
                reinterpret_cast<const Ow7Vec2 *>(&turn.aimPosition));
        }
        else
        {
            heading = nextHeading;
        }
        speed = turn.speed;
        nextSpeed = speed;
        ResetTurnTimer(&turn.timer);
        if (turn.count >= turn.maxCount)
        {
            reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, nextSpeed);
            exFlags &= ~0x10U;
            return 1;
        }
    }
    else
    {
        nextSpeed = speed - turn.timer.currentF * speed / duration;
    }
    reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, nextSpeed);
    TickTurnTimer(&turn.timer);
    return 0;
}

int BulletFrameOwner::StepExMode2()
{
    TurnMotion &turn = *reinterpret_cast<TurnMotion *>(unknownE24 + 0x10);
    const int duration = turn.duration;
    float nextSpeed;
    if (turn.timer.current >= duration)
    {
        if (exSound >= 0)
            g_SoundManager.PlaySfx(exSound);
        ++turn.count;
        const float nextHeading = ::AddAngles(
            Ow7AngleFromPointToPlayer(reinterpret_cast<const Ow7Vec2 *>(&position)), turn.angle);
        if (turn.aimMode == 3)
        {
            heading = nextHeading;
            heading = nextHeading + Ow7AngleFromPointToPlayer(
                reinterpret_cast<const Ow7Vec2 *>(&turn.aimPosition));
        }
        else
        {
            heading = nextHeading;
        }
        speed = turn.speed;
        nextSpeed = speed;
        ResetTurnTimer(&turn.timer);
        if (turn.count >= turn.maxCount)
        {
            reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, nextSpeed);
            exFlags &= ~0x10U;
            return 1;
        }
    }
    else
    {
        nextSpeed = speed - turn.timer.currentF * speed / duration;
    }
    reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, nextSpeed);
    TickTurnTimer(&turn.timer);
    return 0;
}

} // namespace th128
