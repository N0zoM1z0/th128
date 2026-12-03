#include "BulletFrame.hpp"
#include "AnmHelpers.hpp"
#include "AnmResource.hpp"
#include "BulletHelpers.hpp"
#include "CardActivityViews.hpp"
#include "CardIceHelpers.hpp"
#include "EnemyDeath.hpp"
#include "MotionPopupHelpers.hpp"
#include "OpusWave09.hpp"
#include "OpusWave18.hpp"
#include "PlayerGraze.hpp"
#include "ZeroCallMedium11.hpp"

namespace th128 {
// The ANM scalar implementation is currently internal to its TU. This logical
// boundary denotes the same 0x0040CCF0 provider, pending shared ownership.
float AdvanceBulletScale(AnmVmScalarTransition *transition);

namespace {
inline void TickRunningBulletTimer(ZunTimer *timer) {
    timer->previous = timer->current;
    if (*timer->gameSpeed > (double)0.99f && *timer->gameSpeed < 1.01f) {
        ++timer->current;
        timer->currentF = (float)((double)timer->currentF + 1.0);
    } else {
        const float time = timer->currentF + *timer->gameSpeed;
        timer->currentF = time;
        timer->current = (int)time;
    }
}
struct BulletMovement : ZunVec3 {
    BulletMovement(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};
inline BulletMovement ScaleBulletVector(const ZunVec3 &value, float factor) {
    return BulletMovement(value.x * factor, value.y * factor, value.z * factor);
}
inline BulletMovement ScaleBulletVector(const ZunVec3 &value, double factor) {
    return BulletMovement((float)((double)value.x * factor),
        (float)((double)value.y * factor), (float)((double)value.z * factor));
}
}

int BulletFrameOwner::Update() {
    TickRunningBulletTimer(&lifetime);
    if (flags & 8U) goto removed;
    if (exFlags & 0x400000U) {
        scale = AdvanceBulletScale(&scaleTransition);
        if (scaleTransition.duration == 0) {
            exFlags &= ~0x400000U;
            if (scale == 1.0f) flags &= ~0x40U;
        }
    }
    switch (state) {
    case 2:
        position += ScaleBulletVector(ScaleBulletVector(velocity, g_TimeScale), 0.5);
        if (age.current >= 8 && (flags & 2U)) {
            int collision;
            if (!(flags & 0x10U)) {
                if (!(flags & 0x40U)) {
                    collision = g_EnemyFramePlayer->CollideRectangle(
                        reinterpret_cast<const CoreFloat3 *>(&position), &hitbox);
                } else {
                    IbVec2 size;
                    size.x = hitbox.x * scale;
                    size.y = hitbox.y * scale;
                    collision = g_EnemyFramePlayer->CollideRectangle(
                        reinterpret_cast<const CoreFloat3 *>(&position), &size);
                }
            } else {
                float radius = hitbox.x;
                if (flags & 0x40U) radius *= scale;
                collision = g_EnemyFramePlayer->CollideCircle(
                    reinterpret_cast<const CoreFloat3 *>(&position), radius);
            }
            if (collision == 1) {
                state = 3;
                reinterpret_cast<CardAnmVmMini *>(&animation)->SetInterrupt(1);
                if (shadow.flags & 1U) reinterpret_cast<CardAnmVmMini *>(&shadow)->SetInterrupt(1);
                if (cancelScript >= 0) {
                    reinterpret_cast<EnemyWorldAnimationResource *>(
                        g_CardEffectResources->resource)->Create(23, cancelScript,
                            reinterpret_cast<const CoreFloat3 *>(&position));
                }
                break;
            }
            if (collision == 2 && !(flags & 4U)) {
                RegisterPlayerGraze(reinterpret_cast<const CoreFloat3 *>(&position));
                flags |= 4U;
            }
        }
        if (animation.integerVariables[0] == 0) break;
        state = 1;
        // The target enters active motion immediately after the half-step.
    case 1:
        {
            int repeat;
            do {
                ProcessExInstructions();
                if (exFlags == 0) break;
                repeat = 0;
                if (exFlags & 1U) repeat = StepExFlag1();
                if (exFlags & 4U) repeat += reinterpret_cast<Ow18Bullet *>(this)->AccelStep();
                if (exFlags & 0x200000U) repeat += reinterpret_cast<Ow18Bullet *>(this)->AccelStepEx();
                if (exFlags & 8U) repeat += StepExFlag8();
                if (exFlags & 0x10U) {
                    switch (exMode) {
                    case 0: repeat += StepExMode0(); break;
                    case 1: repeat += StepExMode1(); break;
                    case 2: repeat += StepExMode2(); break;
                    }
                }
                if (exFlags & 0x40U) repeat += StepExFlag40();
                if (exFlags & 0x20000U) repeat += StepExFlag20000();
                if (exFlags & 0x80000U)
                    repeat += reinterpret_cast<TimedBulletMove *>(this)->MoveAndResetTimer();
                if (exFlags & 0x100U) repeat += StepExFlag100();
                if (exFlags & 0x80000000U) {
                    if (timeout.current <= 0) {
                        exFlags ^= 0x80000000U;
                        ++repeat;
                    } else timeout.Add(-1.0f);
                }
                if (cooldown != 0) --cooldown;
            } while (repeat != 0);
        }
        position += ScaleBulletVector(velocity, g_TimeScale);
        if (flags & 2U) {
            int collision;
            if (!(flags & 0x10U)) {
                if (!(flags & 0x40U)) {
                    collision = g_EnemyFramePlayer->CollideRectangle(
                        reinterpret_cast<const CoreFloat3 *>(&position), &hitbox);
                } else {
                    IbVec2 size;
                    size.x = hitbox.x * scale;
                    size.y = hitbox.y * scale;
                    collision = g_EnemyFramePlayer->CollideRectangle(
                        reinterpret_cast<const CoreFloat3 *>(&position), &size);
                }
            } else {
                float radius = hitbox.x;
                if (flags & 0x40U) radius *= scale;
                collision = g_EnemyFramePlayer->CollideCircle(
                    reinterpret_cast<const CoreFloat3 *>(&position), radius);
            }
            if (collision == 1) {
                state = 3;
                reinterpret_cast<CardAnmVmMini *>(&animation)->SetInterrupt(1);
                if (cancelScript >= 0) {
                    AnmId id = reinterpret_cast<EnemyWorldAnimationResource *>(
                        g_CardEffectResources->resource)->Create(23, cancelScript,
                            reinterpret_cast<const CoreFloat3 *>(&position));
                    AnmVm *effect = AnmHelpers::ResolveVmIdPtr(&id);
                    const BulletMovement movement = ScaleBulletVector(
                        ScaleBulletVector(velocity, g_TimeScale), 10.0);
                    Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(effect),
                        &g_Zc11CamPos,
                        reinterpret_cast<const Zc11Float3 *>(&movement), 30, 6);
                }
            } else if (collision == 2 && !(flags & 4U)) {
                RegisterPlayerGraze(reinterpret_cast<const CoreFloat3 *>(&position));
                flags |= 4U;
            }
        }
        break;
    case 5:
        if (age.current < 3) break;
        if (age.current == 3) {
            reinterpret_cast<CardAnmVmMini *>(&animation)->SetInterrupt(1);
            if (cancelScript >= 0) {
                AnmId id = reinterpret_cast<EnemyWorldAnimationResource *>(
                    g_CardEffectResources->resource)->Create(23, cancelScript,
                        reinterpret_cast<const CoreFloat3 *>(&position));
                AnmVm *effect = AnmHelpers::ResolveVmIdPtr(&id);
                const BulletMovement movement = ScaleBulletVector(
                    ScaleBulletVector(velocity, g_TimeScale), 10.0);
                Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(effect),
                    &g_Zc11CamPos,
                    reinterpret_cast<const Zc11Float3 *>(&movement), 30, 6);
            }
        }
        // State five joins the dying half-step after age three.
    case 3:
        position += ScaleBulletVector(ScaleBulletVector(velocity, g_TimeScale), 0.5);
        break;
    }
    if (animation.anmFileEntry != NULL) {
        if (exFlags & 0x1000U) reinterpret_cast<Ow9Bullet *>(this)->WrapAround();
        if (!(exFlags & 0x100U) && boundsGrace < 1) {
            if (reinterpret_cast<BulletBoundsCheck *>(&position)->IsOutOfBoundsTall(
                animation.anmFileEntry->spriteWidth,
                animation.anmFileEntry->spriteHeight)) goto removed;
        }
    }
    if (cooldown != 0) --cooldown;
    if (boundsGrace > 0) --boundsGrace;
    if (animation.Update() != 0) goto removed;
    if (shadow.flags & 1U) shadow.Update();
    return 0;
removed:
    reinterpret_cast<BulletItemMini *>(this)->ResetTimersAndClearFlag0();
    return -1;
}
}
