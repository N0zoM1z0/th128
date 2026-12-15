#include "EnemyFrame.hpp"
#include "EnemyFrameAnimation.hpp"
#include "AnmResource.hpp"
#include "Supervisor.hpp"
#include "AnmHelpers.hpp"
#include "EnemyCheckInterrupts.hpp"
#include "LowFpuWaveA.hpp"
#include "SoundManager.hpp"
#include "UpdateTimer.hpp"
#include <math.h>
#include <string.h>

extern "C" __declspec(dllimport) CoreFloat3 *__stdcall D3DXVec3Normalize(
    CoreFloat3 *out, const CoreFloat3 *in);

namespace th128 {
namespace {
inline AnmVm *ResolveAnimation(AnmId &id) {
    AnmVm *animation = g_AnmManager->GetVmById(id);
    if (animation == NULL) id.id = 0;
    return animation;
}
__forceinline void PublishMotionHeading(AnmId &id, float heading) {
    AnmVm *main = AnmHelpers::ResolveVmIdPtr(&id);
    main->flags |= 4U;
    main->unknown02C = heading;
}

__forceinline const ZunVec3 *InitializeDirectionalVm(AnmVm *vm, int state, const ZunVec3 *position) {
    if (state >= 0) vm->scriptState = state;
    vm->stateFlags |= 2U;
    vm->position = *position;
    return position;
}

inline void TickFrameTimer(ZunTimer &timer) {
    timer.previous = timer.current;
    if (*timer.gameSpeed > (double)0.99f && *timer.gameSpeed < 1.01f) {
        ++timer.current;
        timer.currentF = (float)(timer.currentF + 1.0);
    } else {
        const double &rate = (double)*timer.gameSpeed;
        const float next = (float)(rate + timer.currentF);
        timer.currentF = next;
        timer.current = (int)next;
    }
}
}

AnmId EnemyFrameAnimationResource::Create(const ZunVec3 *position,
    int script, int state) {
    AnmResource *resource = reinterpret_cast<AnmResource *>(this);
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;
    AnmVm *vm = AllocateAnmVm();
    resource->BindVmAtPosition(vm, script, InitializeDirectionalVm(vm, state, position));
    AnmId id;
    id = vm->RegisterWorldVmAtTail();
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

int EnemyFrameData::Update() {
    if (flags & 0x80000U) return 0;
    flags |= 0x80000U;
    const CoreMotionState &motion = current;
    previous.pos = motion.pos;
    previous.vel = motion.vel;
    previous.speed = motion.speed;
    previous.angle = motion.angle;
    previous.radius = motion.radius;
    previous.radiusVel = motion.radiusVel;
    previous.ellipseAngle = motion.ellipseAngle;
    previous.ellipseScaleY = motion.ellipseScaleY;
    previous.flags = motion.flags;

    EmVec2 pair;
    if (relativePolar.duration != 0) {
        StepEnemyFramePair(&relativePolar, &pair);
        if (!(relative.flags & 3U))
            relative.angle = EclRunNormalizeAngle(EclRunNormalizeAngle(pair.x));
        relative.speed = pair.y;
    }
    if (relativeOrbit.duration != 0) {
        StepEnemyFramePair(&relativeOrbit, &pair);
        relative.radius = pair.x;
        relative.radiusVel = pair.y;
    }
    if (absolutePolar.duration != 0) {
        StepEnemyFramePair(&absolutePolar, &pair);
        if (!(absolute.flags & 1U))
            absolute.angle = EclRunNormalizeAngle(EclRunNormalizeAngle(pair.x));
        absolute.speed = pair.y;
    }
    if (absoluteOrbit.duration != 0) {
        StepEnemyFramePair(&absoluteOrbit, &pair);
        absolute.radius = pair.x;
        absolute.radiusVel = pair.y;
    }
    float sampledPosition[3];
    CoreMotionState *relativeMotion;
    if (relativePosition.duration != 0) {
        relativeMotion = &relative;
        const float *value = InterpolateVector(&relativePosition, sampledPosition);
        const CoreFloat3 velocity = {
            value[0] - relativeMotion->pos.x,
            value[1] - relativeMotion->pos.y,
            value[2] - relativeMotion->pos.z,
        };
        relative.vel = velocity;
    } else {
        relativeMotion = &relative;
        relativeMotion->UpdateVelocity();
    }
    CoreMotionState *absoluteMotion;
    if (absolutePosition.duration != 0) {
        absoluteMotion = &absolute;
        const float *value = InterpolateVector(&absolutePosition, sampledPosition);
        const CoreFloat3 velocity = {
            value[0] - absoluteMotion->pos.x,
            value[1] - absoluteMotion->pos.y,
            value[2] - absoluteMotion->pos.z,
        };
        absolute.vel = velocity;
    } else {
        absoluteMotion = &absolute;
        absoluteMotion->UpdateVelocity();
    }
    relativeMotion->StepPosition();
    if (flags & 0x8000000U) {
        CoreFloat3 &position = absoluteMotion->pos;
        const CoreFloat3 &offset = g_EnemyFrameStageOffset;
        const double &stageX = (double)offset.x;
        position.x = (float)(stageX + position.x);
        const double &stageY = (double)offset.y;
        position.y = (float)(stageY + position.y);
        const double &stageZ = (double)offset.z;
        position.z = (float)(stageZ + position.z);
    }
    absoluteMotion->StepPosition();
    ComposePosition();

    AnmVm *animation = ResolveAnimation(animations[0]);
    if (animation != NULL) {
        width = fabsf(animation->uvScrollY * animation->scaleY);
        height = fabsf(animation->uvScrollX * animation->scaleX);
    }
    const double halfWidth = (double)width * 0.5;
    if (((double)current.pos.x + halfWidth) < -192.0 ||
        ((double)current.pos.x - halfWidth) > 192.0) {
        if ((flags & 0x20000U) && !(flags & 4U)) return -1;
    } else {
        const double halfHeight = (double)height * 0.5;
        if (((double)current.pos.y + halfHeight) < 0.0 ||
            ((double)current.pos.y - halfHeight) > 448.0) {
            if ((flags & 0x20000U) && !(flags & 8U)) return -1;
        } else {
            flags |= 0x20000U;
        }
    }
    const float deltaTime = *age.gameSpeed;
    if (vm->RunAllContexts(deltaTime) != 0) return -1;
    if (afterScript != 0 && (reinterpret_cast<EnemyAfterScriptOwner *>(this)->*afterScript)() != 0)
        return -1;
    flags &= ~0x400000U;

    if (!(flags & 0x21U)) {
        int special = 0;
        int amount = damage != NULL ? damage(this) :
            CollectEnemyFrameDamage(&current.pos, hitbox, &special);
        const int playerState = g_EnemyFramePlayer->state;
        if (playerState == 2 || playerState == 0)
            amount /= 5;
        if (g_EnemyFrameGui->active == 0) {
            if (amount > 0) {
                if (special != 0) {
                    const int applied = amount < hp.hp ? amount : (amount - hp.hp) / 4 + hp.hp;
                    g_EnemyFrameManager->damageFromSpecial += applied;
                } else {
                    g_EnemyFrameManager->damageFromNormal += amount;
                }
            }
            if (amount != 0) {
                if (Drop4B8934::IsFlag0And6()) amount /= 30;
                if (!(flags & 0x10U) && damageProtection.current <= 0)
                    hp.ApplyDamage(amount);
                const char *sub = reinterpret_cast<EciEnemy *>(vm)->CheckInterrupts();
                if (sub != NULL) {
                    if (special != 0) drop.Commit();
                    SetUpdateTimerCurrent(&age, 0);
                    reinterpret_cast<EclHostClean *>(vm)->FreeList();
                    reinterpret_cast<LfaEclVm *>(vm)->Reset();
                    EclRunVm *const script = vm;
                    script->activeContext->curInstr = script->resource->FindSub(sub);
                    script->activeContext->time = 0.0f;
                    const float restartStep = *age.gameSpeed;
                    if (vm->RunAllContexts(restartStep) != 0) return -1;
                }
                if ((hp.hp <= 0) & !(flags & 0x80U)) {
                    if (special != 0) drop.Commit();
                    if (FinishEnemyFrameDeath(vm) != 0) return 1;
                }
                flags |= 0x400000U;
            }
        }
    }
    if ((hp.flags14 & 2U) && FinishEnemyFrameDeath(vm) != 0) return 1;
    const char *sub = reinterpret_cast<EciEnemy *>(vm)->CheckInterrupts();
    if (sub != NULL) {
        SetUpdateTimerCurrent(&age, 0);
        reinterpret_cast<EclHostClean *>(vm)->FreeList();
        reinterpret_cast<LfaEclVm *>(vm)->Reset();
        EclRunVm *const script = vm;
        script->activeContext->curInstr = script->resource->FindSub(sub);
        script->activeContext->time = 0.0f;
    }
    CoreFloat3 positionScratch;
    if (!(flags & 0x22U) && collisionProtection.current <= 0 && !(flags & 0x8000000U)) {
        if (collision != NULL) {
            collision(this);
        } else if (!(flags & 0x8000U)) {
            g_EnemyFramePlayer->CollideCircle(&motion.pos, (float)((double)hitbox[2] * 0.5));
        } else {
            AnmVm *main = AnmHelpers::ResolveVmIdPtr(&animations[0]);
            positionScratch.x = 0.0f;
            positionScratch.y = (float)((double)hitbox[3] * 0.5);
            positionScratch.z = 0.0f;
            const float angle = EclRunNormalizeAngle((float)((double)main->unknown02C +
                (double)1.57079637050628662109375f));
            EclRunRotateVec2(reinterpret_cast<EclRunVec2 *>(&positionScratch),
                reinterpret_cast<const EclRunVec2 *>(&positionScratch), angle);
            positionScratch.x = motion.pos.x + positionScratch.x;
            positionScratch.y = motion.pos.y + positionScratch.y;
            positionScratch.z = motion.pos.z + positionScratch.z;
            g_EnemyFramePlayer->CollideBox(&positionScratch, main->unknown02C, hitbox[2], hitbox[3]);
        }
    }

    if (!(g_EnemyFrameSupervisor->flags & 2U)) {
        if (flags & 0x200000U) {
            int offset = 0;
            const int nextDirection = current.vel.x < (double)-0.03f ? -1 :
                (current.vel.x > (double)0.03f ? 1 : 0);
            if (direction != nextDirection) {
                switch (direction) {
                case 1: offset = nextDirection != 0 ? 1 : 4; break;
                case 0: offset = nextDirection == -1 ? 1 : 2; break;
                case -1: offset = nextDirection != 0 ? 2 : 3; break;
                }
                AnmResource *resource = AnmHelpers::ResolveVmIdPtr(&animations[0])->resource;
                ZunVec3 position = AnmHelpers::ResolveVmIdPtr(&animations[0])->secondaryPosition;
                direction = nextDirection;
                AnmHelpers::DeleteVmByIdPtr(&animations[0]);
                animations[0] = reinterpret_cast<EnemyFrameAnimationResource *>(resource)->Create(&position,
                    directionScript + offset, layer + 7);
            }
        }
        animation = ResolveAnimation(animations[0]);
        if (animation != NULL && (AnmHelpers::ResolveVmIdPtr(&animations[0])->flags & 0x40000000U)) {
            PublishMotionHeading(animations[0], atan2f(current.vel.y, current.vel.x));
        }
    }
    AnmManager *animationManager;
    if (!(flags & 0x8000000U)) {
        for (int i = 0; i < 14; ++i) {
            AnmVm *child = ResolveAnimation(animations[i]);
            if (child == NULL) continue;
            const CoreFloat3 &origin = motion.pos;
            const CoreFloat3 &offset = animationOffsets[i];
            positionScratch.x = offset.x + origin.x;
            const double &y = (double)origin.y;
            positionScratch.y = (float)(y + offset.y);
            positionScratch.z = origin.z + offset.z;
            if (animationParents[i] >= 0) {
                AnmVm *parent = ResolveAnimation(animations[animationParents[i]]);
                const ZunVec3 &secondary = parent->secondaryPosition;
                const double &local = (double)positionScratch.x;
                positionScratch.x = (float)(local + secondary.x);
                positionScratch.y = secondary.y + positionScratch.y;
                positionScratch.z = secondary.z + positionScratch.z;
            }
            child->position.x = (float)((double)positionScratch.x + 128.0 + 192.0);
            child->position.y = (float)((double)positionScratch.y + 16.0);
            child->position.z = positionScratch.z;
            const unsigned int childFlags = child->flags;
            if (childFlags & 0x40000000U) {
                child->unknown02C = current.angle;
                child->flags = childFlags | 4U;
            }
        }
        animationManager = g_AnmManager;
    } else {
        animationManager = g_AnmManager;
        const CoreFloat3 &position = motion.pos;
        const AnmId *id = animations;
        int left = 14;
        do {
            AnmVm *child = animationManager->GetVmById(*id);
            if (child != NULL) {
                memcpy(&child->position, &position, sizeof(child->position));
            }
            ++id;
        } while (--left != 0);
    }
    animation = animationManager->GetVmById(animations[0]);
    if (animation == NULL) {
        animations[0].id = 0;
    } else {
        if (flashTicks == 0) {
            if (flags2 & 1U) {
                if (age.current % 4 == 0) {
                    animation->secondaryColor = 0xFFFF00FFU;
                    animation->flags = (animation->flags & 0xFFFDFFFFU) | 0x10000U;
                } else {
                    animation->flags &= 0xFFFCFFFFU;
                }
            }
            if (flags & 0x400000U) {
                animation->secondaryColor = 0xFF0000FFU;
                animation->flags = (animation->flags & 0xFFFDFFFFU) | 0x10000U;
                const int sound = hitSound;
                flashTicks = 4;
                if (sound < 0) {
                    bool low = false;
                    if (flags & 0x81000000U) {
                        const unsigned int spell = g_EnemyFrameSpell->flags;
                        const unsigned int activeSpell = spell & 1U;
                        if (activeSpell == 0 || !(spell & 0x10U)) {
                            low = (activeSpell != 0 && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 200) ||
                                  (activeSpell == 0 && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 900);
                        }
                    }
                    if (low) g_SoundManager.PlaySfxWithPan(0x24, current.pos.x);
                    else g_SoundManager.PlaySfxWithPan(0x23, current.pos.x);
                } else {
                    g_SoundManager.PlaySfxWithPan(sound, current.pos.x);
                }
            } else if (age.current % 4 != 0) {
                animation->flags &= 0xFFFCFFFFU;
            } else if (flags & 0x81000000U) {
                const unsigned int spell = g_EnemyFrameSpell->flags;
                const unsigned int activeSpell = spell & 1U;
                if ((activeSpell == 0 || !(spell & 0x10U)) &&
                    ((activeSpell != 0 && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 100) ||
                     (activeSpell == 0 && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 500))) {
                    animation->secondaryColor = 0xFF0000FFU;
                    animation->flags = (animation->flags & 0xFFFDFFFFU) | 0x10000U;
                }
            }
        } else {
            animation->flags &= 0xFFFCFFFFU;
            --flashTicks;
        }
    }

    if (mesh != NULL) {
        const float radius = meshRadius;
        EmVec2 phase;
        memcpy(&phase, &meshPhaseX, sizeof(phase));
        EndVec3 *base = mesh->positions;
        if (meshRadius < meshRadiusGoal)
            meshRadius = (float)((double)g_TimeScale * 2.0 + meshRadius);
        const float extent = (float)((double)radius * 2.0 + 40.0);
        const CoreFloat3 rectangleOrigin = motion.pos;
        mesh->SetRectangle((float)((double)rectangleOrigin.x - radius - 20.0),
            (float)((double)rectangleOrigin.y - radius - 20.0), extent, extent);
        sampledPosition[0] = (float)((double)motion.pos.x + 128.0 + 192.0);
        sampledPosition[1] = (float)((double)motion.pos.y + 16.0);
        sampledPosition[2] = motion.pos.z;
        EndMeshVert *nextVertex = mesh->verts;
        for (int column = 0; column < mesh->cols; ++column) {
            for (int row = 0; row < mesh->rows; ++row, ++base) {
                EndMeshVert *vertex = nextVertex++;
                CoreFloat3 &delta = positionScratch;
                delta.x = base->x - sampledPosition[0];
                delta.y = base->y - sampledPosition[1];
                delta.z = base->z - sampledPosition[2];
                const double radiusSquared = (double)radius * radius;
                const float distanceSquared = delta.x * delta.x + delta.y * delta.y;
                float weight = (float)(radiusSquared - (double)distanceSquared);
                if (weight >= 0.0f) {
                    weight = (float)((double)weight / radiusSquared);
                    vertex->color = meshColor;
                    unsigned char *channels = reinterpret_cast<unsigned char *>(&vertex->color);
                    channels[3] = 255;
                    channels[2] = (unsigned char)(int)(255.0 - (double)weight * (255 - channels[2]));
                    channels[1] = (unsigned char)(int)(255.0 - (double)(255 - channels[1]) * weight);
                    channels[0] = (unsigned char)(int)(255.0 - (double)(255 - channels[0]) * weight);
                    const float displacement = (float)((double)weight * 32.0);
                    D3DXVec3Normalize(&delta, &delta);
                    delta.x = displacement * delta.x;
                    delta.y = displacement * delta.y;
                    delta.z = displacement * delta.z;
                    const float sx = sinf(phase.x);
                    delta.x = (float)((double)(sx * weight) * 8.0 + delta.x);
                    const float sy = sinf(phase.y);
                    delta.y = (float)((double)(sy * weight) * 8.0 + delta.y);
                    const double &offsetX = (double)delta.x;
                    vertex->pos.x = (float)(offsetX + vertex->pos.x);
                    const double &offsetY = (double)delta.y;
                    vertex->pos.y = (float)(offsetY + vertex->pos.y);
                    vertex->pos.z = 0.0f;
                    base->z = 0.0f;
                } else {
                    reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;
                }
                phase.x = EclRunNormalizeAngle((float)((double)phase.x + (double)0.098174773156642913818359375f));
                phase.y = EclRunNormalizeAngle((float)((double)phase.y - (double)0.0490873865783214569091796875f));
                if (base->x <= 128.0f) {
                    base->x = vertex->pos.x = 129.0f;
                } else if (base->x >= 512.0f) {
                    base->x = vertex->pos.x = 511.0f;
                }
                if (base->y <= 16.0f) {
                    base->y = vertex->pos.y = 17.0f;
                } else if ((double)base->y >= 464.0) {
                    base->y = vertex->pos.y = 463.0f;
                }
                vertex->u = (float)((double)base->x / 640.0);
                vertex->v = (float)((double)base->y / 480.0);
                if (vertex->u < 0.0f) vertex->u = 0.0f;
                if (vertex->v < 0.0f) vertex->v = 0.0f;
            }
        }
        const float stepX = (float)((double)g_TimeScale * (double)0.19634954631328582763671875f);
        meshPhaseX = EclRunNormalizeAngle(stepX + meshPhaseX);
        const float stepY = (float)((double)g_TimeScale * (double)0.098174773156642913818359375f);
        meshPhaseY = EclRunNormalizeAngle(stepY + meshPhaseY);
    }
    if (damageProtection.current > 0) damageProtection.Add(-1.0f);
    if (collisionProtection.current > 0) collisionProtection.Add(-1.0f);
    TickFrameTimer(age2);
    TickFrameTimer(age);
    return 0;
}
}
