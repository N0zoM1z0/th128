#include "BulletFrame.hpp"
#include "AnmHelpers.hpp"
#include "AnmResource.hpp"
#include "BulletHelpers.hpp"
#include "CardActivityViews.hpp"
#include "CardIceHelpers.hpp"
#include "EclVmRun.hpp"
#include "EnemyDeath.hpp"
#include "MotionPopupHelpers.hpp"
#include "OpusWave09.hpp"
#include "OpusWave18.hpp"
#include "PlayerGraze.hpp"
#include "ZeroCallMedium11.hpp"

namespace th128 {

namespace {
inline void TickRunningBulletTimer(ZunTimer *timer) {
    timer->previous = timer->current;
    if (*timer->gameSpeed > (double)0.99f && *timer->gameSpeed < 1.01f) {
        ++timer->current;
        timer->currentF += 1.0f;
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
}

int BulletFrameOwner::Update() {
    TickRunningBulletTimer(&lifetime);
    if (flags & 8U) { reinterpret_cast<BulletItemMini *>(this)->ResetTimersAndClearFlag0(); return -1; }
    if (exFlags & 0x400000U) {
        scale = EclRunInterpScalar(reinterpret_cast<EclRunInterp *>(&scaleTransition));
        if (scaleTransition.duration == 0) {
            exFlags &= ~0x400000U;
            if (scale == 1.0f) flags &= ~0x40U;
        }
    }
    switch (state) {
    case 2:
        position += ScaleBulletVector(ScaleBulletVector(velocity, g_TimeScale), 0.5f);
        if (age.current >= 8 && (flags & 2U)) {
            int collision;
            if (!(flags & 0x40U)) {
                if (!(flags & 0x10U)) {
                    collision = g_EnemyFramePlayer->CollideRectangle(reinterpret_cast<const CoreFloat3 *>(&position), &hitbox);
                } else {
                    collision = g_EnemyFramePlayer->CollideCircle(reinterpret_cast<const CoreFloat3 *>(&position), hitbox.x);
                }
            } else {
                if (!(flags & 0x10U)) {
                    const float hitboxScale = scale;
                    const IbVec2 &primaryHitbox = hitbox;
                    IbVec2 size(primaryHitbox.x * hitboxScale, primaryHitbox.y * hitboxScale);
                    collision = g_EnemyFramePlayer->CollideRectangle(reinterpret_cast<const CoreFloat3 *>(&position), &size);
                } else {
                    collision = g_EnemyFramePlayer->CollideCircle(reinterpret_cast<const CoreFloat3 *>(&position), hitbox.x * scale);
                }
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
            if (!(flags & 0x40U)) {
                if (!(flags & 0x10U)) {
                    collision = g_EnemyFramePlayer->CollideRectangle(reinterpret_cast<const CoreFloat3 *>(&position), &hitbox);
                } else {
                    collision = g_EnemyFramePlayer->CollideCircle(reinterpret_cast<const CoreFloat3 *>(&position), hitbox.x);
                }
            } else {
                if (!(flags & 0x10U)) {
                    const float hitboxScale = scale;
                    const IbVec2 &primaryHitbox = hitbox;
                    IbVec2 size(primaryHitbox.x * hitboxScale, primaryHitbox.y * hitboxScale);
                    collision = g_EnemyFramePlayer->CollideRectangle(reinterpret_cast<const CoreFloat3 *>(&position), &size);
                } else {
                    collision = g_EnemyFramePlayer->CollideCircle(reinterpret_cast<const CoreFloat3 *>(&position), hitbox.x * scale);
                }
            }
            if (collision == 1) {
                state = 3;
                reinterpret_cast<CardAnmVmMini *>(&animation)->SetInterrupt(1);
                if (cancelScript >= 0) {
                    EnemyWorldAnimationResource *const resource =
                        reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource);
                    // VC10 permits taking the return object's address during this call.
                    AnmVm *effect = AnmHelpers::ResolveVmIdPtr(&resource->Create(
                        23, cancelScript, reinterpret_cast<const CoreFloat3 *>(&position)));
                    const BulletMovement movement = ScaleBulletVector(
                        ScaleBulletVector(velocity, g_TimeScale), 10.0f);
                    Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(effect),
                        30, 6, &g_Zc11CamPos, reinterpret_cast<const Zc11Float3 *>(&movement));
                }
            } else {
                switch (collision) {
                case 2:
                    if (!(flags & 4U)) {
                        RegisterPlayerGraze(reinterpret_cast<const CoreFloat3 *>(&position));
                        flags |= 4U;
                    }
                    break;
                }
            }
        }
        break;
    case 5: {
        const int elapsed = age.current;
        if (elapsed < 3) break;
        if (elapsed == 3) {
            reinterpret_cast<CardAnmVmMini *>(&animation)->SetInterrupt(1);
            if (cancelScript >= 0) {
                EnemyWorldAnimationResource *const resource =
                    reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource);
                AnmVm *effect = AnmHelpers::ResolveVmIdPtr(&resource->Create(
                    23, cancelScript, reinterpret_cast<const CoreFloat3 *>(&position)));
                const BulletMovement movement = ScaleBulletVector(
                    ScaleBulletVector(velocity, g_TimeScale), 10.0f);
                Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(effect),
                    30, 6, &g_Zc11CamPos, reinterpret_cast<const Zc11Float3 *>(&movement));
            }
        }
        // State five joins the dying half-step after age three.
    }
    case 3:
        position += ScaleBulletVector(ScaleBulletVector(velocity, g_TimeScale), 0.5f);
        break;
    }
    if (animation.anmFileEntry != NULL) {
        if (exFlags & 0x1000U) reinterpret_cast<Ow9Bullet *>(this)->WrapAround();
        if (!(exFlags & 0x100U) && boundsGrace < 1) {
            if (reinterpret_cast<BulletBoundsCheck *>(&position)->IsOutOfBoundsTall(
                animation.anmFileEntry->spriteWidth,
                animation.anmFileEntry->spriteHeight)) { reinterpret_cast<BulletItemMini *>(this)->ResetTimersAndClearFlag0(); return -1; }
        }
    }
    if (cooldown != 0) --cooldown;
    if (boundsGrace > 0) --boundsGrace;
    if (animation.Update() != 0) { reinterpret_cast<BulletItemMini *>(this)->ResetTimersAndClearFlag0(); return -1; }
    if (shadow.flags & 1U) shadow.Update();
    return 0;
}
}
