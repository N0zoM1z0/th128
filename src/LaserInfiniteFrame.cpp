#include "LaserInfiniteFrame.hpp"

#include "AngleMath.hpp"
#include "AnmResource.hpp"
#include "AnmVm.hpp"
#include "EnemyFrame.hpp"
#include "LaserData.hpp"
#include "LowFpuWaveB.hpp"
#include "UpdateTimer.hpp"
#include "ZunMath.hpp"
#include "ZunTimer.hpp"

#include <string.h>

namespace th128 {
struct LaserFrameBoss {
    unsigned char unknown0000[0x11FC];
    ZunVec3 position;                           // +0x11FC
};

struct LaserFrameEnemyMgr {
    unsigned char unknown00[0x5C];
    LaserFrameBoss *boss;                       // +0x5C
};
namespace {
// Slot 8, which cancels the beam where the player's bomb or death reaches it.
struct LaserBoxCancel {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int CancelInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle,
        int unused, int skipProtected);
};

inline void PublishInfiniteOrigin(ZunVec3 &out, const ZunVec3 &step, const ZunVec3 &position)
{
    out.x = step.x + position.x;
    out.y = position.y + step.y;
    out.z = position.z + step.z;
}

__forceinline void SetBeamScale(float &component, unsigned int &flags, const float &value,
    const float &divisor)
{
    const double ratio = (double)value / divisor;
    flags |= 8;
    component = (float)ratio;
}
}
}

extern th128::LaserFrameEnemyMgr *g_LaserFrameEnemyMgr;    // 0x004B8948

namespace th128 {
// 0x0042D770
int LaserInfiniteFrame::Update()
{
    LaserDataInf &dispatch = reinterpret_cast<LaserDataInf &>(*this);
    dispatch.Slot01();
    if (commands != 0) {
        if (commands & 0x80000000U) {
            if (delay.current <= 0)
                commands ^= 0x80000000U;
            else
                delay.Add(-1.0f);
        }
        if (protectedFrames != 0)
            --protectedFrames;
    }

    if (length < targetLength) {
        const float next = length + speed * g_LfbTimeScale;
        length = next;
        if (targetLength < next)
            length = targetLength;
    }
    angle = AddAngles(angle, spin * g_LfbTimeScale);
    if (followBoss) {
        LaserFrameBoss *const boss = g_LaserFrameEnemyMgr->boss;
        // Copy the boss coordinate words without floating-point conversion.
        if (boss != 0)
            memcpy(&position, &boss->position, sizeof(position));
    }
    const ZunVec3 step = {velocity.x * g_LfbTimeScale, velocity.y * g_LfbTimeScale,
        velocity.z * g_LfbTimeScale};
    PublishInfiniteOrigin(position, step, position);

    switch (phase) {
    case 3:
        if (phaseTimer.current >= lineFrames) {
            SetUpdateTimerCurrent(&phaseTimer, 0);
            phase = 4;
        }
        break;
    case 4: {
        const int frames = widenFrames;
        if (phaseTimer.current >= frames) {
            SetUpdateTimerCurrent(&phaseTimer, 0);
            width = targetWidth;
            phase = 2;
        } else {
            width = targetWidth * phaseTimer.currentF / frames;
            break;
        }
    }
    case 2:
        if (phaseTimer.current >= holdFrames) {
            SetUpdateTimerCurrent(&phaseTimer, 0);
            phase = 5;
        } else {
            break;
        }
        // A completed hold begins shrinking on this frame.
    case 5: {
        const int frames = shrinkFrames;
        if (phaseTimer.current >= frames)
            return 1;
        width = targetWidth - targetWidth * phaseTimer.currentF / frames;
        break;
    }
    }

    if ((phase == 4 || phase == 2) && length > 16.0f) {
        const ZunVec3 point = position;
        const float hitWidth = (float)(width < 32.0f ? width * 0.5 : width - (width + 16.0) / 3.0);
        if (g_EnemyFramePlayer->CollideBox(reinterpret_cast<const CoreFloat3 *>(&point), angle,
                hitWidth, length) == 1) {
            const ZunVec3 extent = {32.0f, 32.0f, 0.0f};
            reinterpret_cast<LaserBoxCancel &>(*this).CancelInBox(
                &g_EnemyFramePlayer->position, &extent, 0.0f, 0, 1);
        }
    }

    AnmVm &main = beam;
    const AnmFileEntry *sprite = beam.anmFileEntry;
    SetBeamScale(main.scaleX, main.flags, width, sprite->spriteWidth);
    sprite = beam.anmFileEntry;
    SetBeamScale(main.scaleY, main.flags, length, sprite->spriteHeight);
    main.Update();
    if (trimmed == 0.0f)
        tip.Update();
    return 0;
}
}
