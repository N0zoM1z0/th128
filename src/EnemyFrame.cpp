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

extern "C" __declspec(dllimport) CoreFloat3 *__stdcall D3DXVec3Normalize(
    CoreFloat3 *out, const CoreFloat3 *in);

namespace th128 {
namespace {
inline void SumPosition(CoreFloat3 &out, const CoreFloat3 &lhs, const CoreFloat3 &rhs) {
    out.x = lhs.x + rhs.x;
    out.y = lhs.y + rhs.y;
    out.z = lhs.z + rhs.z;
}

inline void PositionDifference(CoreFloat3 &out, const CoreFloat3 &lhs, const CoreFloat3 &rhs) {
    const CoreFloat3 delta = {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
    out = delta;
}

inline AnmVm *ResolveAnimation(AnmId &id) {
    AnmVm *animation = g_AnmManager->GetVmById(id);
    if (animation == NULL) id.id = 0;
    return animation;
}
inline void TickFrameTimer(ZunTimer &timer) {
    timer.previous = timer.current;
    if (*timer.gameSpeed > (double)0.99f && *timer.gameSpeed < 1.01f) {
        ++timer.current;
        timer.currentF = (float)(timer.currentF + 1.0);
    } else {
        const float next = *timer.gameSpeed + timer.currentF;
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
    if (state >= 0) vm->scriptState = state;
    vm->stateFlags |= 2U;
    vm->position = *position;
    resource->BindVmAtPosition(vm, script, position);
    AnmId id;
    id = vm->RegisterWorldVmAtTail();
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

__declspec(noinline) void EnemyFrameData::ComposePosition() {
    CoreFloat3 sum;
    SumPosition(sum, relative.pos, absolute.pos);
    PositionDifference(current.vel, sum, current.pos);
    current.StepPosition();
    if (flags & 0x40000U) {
        const double halfWidth = (double)boundsWidth * 0.5;
        if ((double)current.pos.x < (double)boundsCenterX - halfWidth)
            current.pos.x = (float)((double)boundsCenterX - halfWidth);
        else if ((double)current.pos.x > (double)boundsCenterX + halfWidth)
            current.pos.x = (float)((double)boundsCenterX + halfWidth);
        const double halfHeight = (double)boundsHeight * 0.5;
        if ((double)current.pos.y < (double)boundsCenterY - halfHeight)
            current.pos.y = (float)((double)boundsCenterY - halfHeight);
        else if ((double)current.pos.y > (double)boundsCenterY + halfHeight)
            current.pos.y = (float)((double)boundsCenterY + halfHeight);
        PositionDifference(relative.pos, current.pos, absolute.pos);
    }
}

int EnemyFrameData::Update() {
    if (flags & 0x80000U) return 0;
    flags |= 0x80000U;
    previous.pos = current.pos;
    previous.vel = current.vel;
    previous.speed = current.speed;
    previous.angle = current.angle;
    previous.radius = current.radius;
    previous.radiusVel = current.radiusVel;
    previous.ellipseAngle = current.ellipseAngle;
    previous.ellipseScaleY = current.ellipseScaleY;
    previous.flags = current.flags;

    if (relativePolar.duration != 0) {
        EmVec2 temporary;
        const EmVec2 *value = StepEnemyFramePair(&relativePolar, &temporary);
        if (!(relative.flags & 3U))
            relative.angle = EclRunNormalizeAngle(EclRunNormalizeAngle(value->x));
        relative.speed = value->y;
    }
    if (relativeOrbit.duration != 0) {
        EmVec2 temporary;
        const EmVec2 *value = StepEnemyFramePair(&relativeOrbit, &temporary);
        relative.radius = value->x;
        relative.radiusVel = value->y;
    }
    if (absolutePolar.duration != 0) {
        EmVec2 temporary;
        const EmVec2 *value = StepEnemyFramePair(&absolutePolar, &temporary);
        if (!(absolute.flags & 1U))
            absolute.angle = EclRunNormalizeAngle(EclRunNormalizeAngle(value->x));
        absolute.speed = value->y;
    }
    if (absoluteOrbit.duration != 0) {
        EmVec2 temporary;
        const EmVec2 *value = StepEnemyFramePair(&absoluteOrbit, &temporary);
        absolute.radius = value->x;
        absolute.radiusVel = value->y;
    }
    if (relativePosition.duration != 0) {
        float temporary[3];
        const float *value = InterpolateVector(&relativePosition, temporary);
        relative.vel.x = value[0] - relative.pos.x;
        relative.vel.y = value[1] - relative.pos.y;
        relative.vel.z = value[2] - relative.pos.z;
    } else {
        relative.UpdateVelocity();
    }
    if (absolutePosition.duration != 0) {
        float temporary[3];
        const float *value = InterpolateVector(&absolutePosition, temporary);
        absolute.vel.x = value[0] - absolute.pos.x;
        absolute.vel.y = value[1] - absolute.pos.y;
        absolute.vel.z = value[2] - absolute.pos.z;
    } else {
        absolute.UpdateVelocity();
    }
    relative.StepPosition();
    if (flags & 0x8000000U) {
        absolute.pos.x = g_EnemyFrameStageOffset.x + absolute.pos.x;
        absolute.pos.y = g_EnemyFrameStageOffset.y + absolute.pos.y;
        absolute.pos.z = g_EnemyFrameStageOffset.z + absolute.pos.z;
    }
    absolute.StepPosition();
    ComposePosition();

    AnmVm *animation = ResolveAnimation(animations[0]);
    if (animation != NULL) {
        width = (float)fabs((double)(animation->uvScrollY * animation->scaleY));
        height = (float)fabs((double)(animation->uvScrollX * animation->scaleX));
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
    if (vm->RunAllContexts(*age.gameSpeed) != 0) return -1;
    if (afterScript != NULL && afterScript(this) != 0) return -1;
    flags &= ~0x400000U;

    if (!(flags & 0x21U)) {
        int special = 0;
        int amount = damage != NULL ? damage(this) :
            CollectEnemyFrameDamage(&current.pos, hitbox, &special);
        if (g_EnemyFramePlayer->state == 0 || g_EnemyFramePlayer->state == 2)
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
                    vm->activeContext->curInstr = vm->resource->FindSub(sub);
                    vm->activeContext->time = 0.0f;
                    if (vm->RunAllContexts(*age.gameSpeed) != 0) return -1;
                }
                if (hp.hp <= 0 && !(flags & 0x80U)) {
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
        vm->activeContext->curInstr = vm->resource->FindSub(sub);
        vm->activeContext->time = 0.0f;
    }
    if (!(flags & 0x22U) && collisionProtection.current <= 0 && !(flags & 0x8000000U)) {
        if (collision != NULL) {
            collision(this);
        } else if (!(flags & 0x8000U)) {
            g_EnemyFramePlayer->CollideCircle(&current.pos, (float)((double)hitbox[2] * 0.5));
        } else {
            AnmVm *main = AnmHelpers::ResolveVmIdPtr(&animations[0]);
            CoreFloat3 center;
            center.x = 0.0f;
            center.y = (float)((double)hitbox[3] * 0.5);
            center.z = 0.0f;
            const float angle = EclRunNormalizeAngle((float)((double)main->unknown02C +
                (double)1.57079637050628662109375f));
            EclRunRotateVec2(reinterpret_cast<EclRunVec2 *>(&center),
                reinterpret_cast<const EclRunVec2 *>(&center), angle);
            center.x = current.pos.x + center.x;
            center.y = current.pos.y + center.y;
            center.z = current.pos.z + center.z;
            g_EnemyFramePlayer->CollideBox(&center, main->unknown02C, hitbox[2], hitbox[3]);
        }
    }

    if (!(g_EnemyFrameSupervisor->flags & 2U)) {
        if (flags & 0x200000U) {
            const int nextDirection = current.vel.x < (double)-0.03f ? -1 :
                (current.vel.x > (double)0.03f ? 1 : 0);
            if (direction != nextDirection) {
                int offset = 0;
                if (direction == -1) offset = 3 - (nextDirection != 0);
                else if (direction == 0) offset = (nextDirection != -1) + 1;
                else if (direction == 1) offset = 4 - (nextDirection != 0 ? 3 : 0);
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
            const float angle = (float)atan2((double)current.vel.y, (double)current.vel.x);
            AnmVm *main = AnmHelpers::ResolveVmIdPtr(&animations[0]);
            main->flags |= 4U;
            main->unknown02C = angle;
        }
    }
    if (!(flags & 0x8000000U)) {
        for (int i = 0; i < 14; ++i) {
            AnmVm *child = ResolveAnimation(animations[i]);
            if (child == NULL) continue;
            CoreFloat3 position;
            position.x = animationOffsets[i].x + current.pos.x;
            position.y = current.pos.y + animationOffsets[i].y;
            position.z = current.pos.z + animationOffsets[i].z;
            if (animationParents[i] >= 0) {
                AnmVm *parent = ResolveAnimation(animations[animationParents[i]]);
                position.x += parent->secondaryPosition.x;
                position.y = parent->secondaryPosition.y + position.y;
                position.z = parent->secondaryPosition.z + position.z;
            }
            child->position.x = (float)((double)position.x + 128.0 + 192.0);
            child->position.y = (float)((double)position.y + 16.0);
            child->position.z = position.z;
            if (child->flags & 0x40000000U) {
                child->unknown02C = current.angle;
                child->flags |= 4U;
            }
        }
    } else {
        for (int i = 0; i < 14; ++i) {
            AnmVm *child = g_AnmManager->GetVmById(animations[i]);
            if (child != NULL) {
                child->position.x = current.pos.x;
                child->position.y = current.pos.y;
                child->position.z = current.pos.z;
            }
        }
    }
    animation = ResolveAnimation(animations[0]);
    if (animation != NULL) {
        if (flashTicks != 0) {
            animation->flags &= 0xFFFCFFFFU;
            --flashTicks;
        } else {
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
                flashTicks = 4;
                if (hitSound >= 0) {
                    g_SoundManager.PlaySfxWithPan(hitSound, current.pos.x);
                } else {
                    bool low = false;
                    if (flags & 0x81000000U) {
                        const unsigned int spell = g_EnemyFrameSpell->flags;
                        if (!(spell & 1U) || !(spell & 0x10U))
                            low = hp.field08 < ((spell & 1U) ? 200 : 900);
                    }
                    if (low) g_SoundManager.PlaySfxWithPan(0x24, current.pos.x);
                    else g_SoundManager.PlaySfxWithPan(0x23, current.pos.x);
                }
            } else if (age.current % 4 != 0) {
                animation->flags &= 0xFFFCFFFFU;
            } else if (flags & 0x81000000U) {
                const unsigned int spell = g_EnemyFrameSpell->flags;
                if ((!(spell & 1U) || !(spell & 0x10U)) &&
                    hp.field08 < ((spell & 1U) ? 100 : 500)) {
                    animation->secondaryColor = 0xFF0000FFU;
                    animation->flags = (animation->flags & 0xFFFDFFFFU) | 0x10000U;
                }
            }
        }
    }

    if (mesh != NULL) {
        const float radius = meshRadius;
        float phaseX = meshPhaseX;
        float phaseY = meshPhaseY;
        EndVec3 *base = mesh->positions;
        if (meshRadius < meshRadiusGoal)
            meshRadius = (float)((double)g_TimeScale * 2.0 + meshRadius);
        const float extent = (float)((double)radius * 2.0 + 40.0);
        mesh->SetRectangle((float)((double)current.pos.x - radius - 20.0),
            (float)((double)current.pos.y - radius - 20.0), extent, extent);
        const CoreFloat3 center = {
            (float)((double)current.pos.x + 128.0 + 192.0),
            (float)((double)current.pos.y + 16.0), current.pos.z
        };
        EndMeshVert *vertex = mesh->verts;
        for (int column = 0; column < mesh->cols; ++column) {
            for (int row = 0; row < mesh->rows; ++row, ++vertex, ++base) {
                CoreFloat3 delta = { base->x - center.x, base->y - center.y, base->z - center.z };
                const double radiusSquared = (double)radius * radius;
                const float distanceSquared = delta.x * delta.x + delta.y * delta.y;
                float weight = (float)(radiusSquared - (double)distanceSquared);
                if (!(weight >= 0.0f)) {
                    reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;
                } else {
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
                    const float sx = sinf(phaseX);
                    delta.x = (float)((double)(sx * weight) * 8.0 + delta.x);
                    const float sy = sinf(phaseY);
                    delta.y = (float)((double)(sy * weight) * 8.0 + delta.y);
                    vertex->pos.x = delta.x + vertex->pos.x;
                    vertex->pos.y = delta.y + vertex->pos.y;
                    vertex->pos.z = 0.0f;
                    base->z = 0.0f;
                }
                phaseX = EclRunNormalizeAngle((float)((double)phaseX + (double)0.098174773156642913818359375f));
                phaseY = EclRunNormalizeAngle((float)((double)phaseY - (double)0.0490873865783214569091796875f));
                if (base->x <= 128.0f) {
                    vertex->pos.x = base->x = 129.0f;
                } else if (base->x >= 512.0f) {
                    vertex->pos.x = base->x = 511.0f;
                }
                if (base->y <= 16.0f) {
                    vertex->pos.y = base->y = 17.0f;
                } else if ((double)base->y >= 464.0) {
                    vertex->pos.y = base->y = 463.0f;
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
