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
// A checked view keeps the stored handle writable after sampling its ID.
struct FrameAnimationSlot {
    AnmId &id;

    __forceinline AnmVm *Lock(AnmManager *const &manager) {
        AnmVm *vm = manager->GetVmById(id);
        if (vm == NULL) id.id = 0;
        return vm;
    }
};

inline AnmVm *ResolveAnimation(AnmId &id, AnmManager *const &manager) {
    AnmVm *animation = manager->GetVmById(id);
    if (animation == NULL) id.id = 0;
    return animation;
}
__forceinline void PublishMotionHeading(AnmId &id, float heading) {
    AnmVm *main = AnmHelpers::ResolveVmIdPtr(&id);
    main->flags |= 4U;
    main->unknown02C = heading;
}

__forceinline AnmId &MakeDirectionalReplacement(EnemyFrameData &frame, AnmId &id, int nextDirection, int &offset) {
    switch (frame.direction) {
    case 1: offset = nextDirection != 0 ? 1 : 4; break;
    case 0: offset = nextDirection == -1 ? 1 : 2; break;
    case -1: offset = nextDirection != 0 ? 2 : 3; break;
    }
    AnmResource *resource = AnmHelpers::ResolveVmIdPtr(&id)->resource;
    ZunVec3 position = AnmHelpers::ResolveVmIdPtr(&id)->secondaryPosition;
    frame.direction = nextDirection;
    AnmHelpers::DeleteVmByIdPtr(&id);
    return id = reinterpret_cast<EnemyFrameAnimationResource *>(resource)->Create(&position,
        frame.directionScript + offset, frame.layer + 7);
}

__forceinline void RebindDirectionalAnimation(EnemyFrameData &frame, AnmId &id, AnmId *&primary) {
    if (frame.flags & 0x200000U) {
        int offset = 0;
        const int nextDirection = frame.current.vel.x < (double)-0.03f ? -1 :
            (frame.current.vel.x > (double)0.03f ? 1 : 0);
        primary = &(frame.direction == nextDirection ? id : MakeDirectionalReplacement(frame, id, nextDirection, offset));
    } else {
        primary = &id;
    }
}

__forceinline const ZunVec3 *InitializeDirectionalVm(AnmVm *vm, int state, const ZunVec3 *position) {
    if (state >= 0) vm->scriptState = state;
    vm->stateFlags |= 2U;
    vm->position = *position;
    return position;
}

__forceinline bool IsAtFlashThreshold(EclRunVm *const &vm, unsigned int spellFlags) {
    if ((spellFlags & 1U) && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 100) return true;
    return !(spellFlags & 1U) && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 500;
}

__forceinline bool MeshHasNextRow(const EnemyFrameData &frame, int row) {
    // Reload the live row bound from the mesh that the frame owns.
    EnemyFrameMesh *const *__restrict member = &frame.mesh;
    return row < (*member)->rows;
}

__forceinline void TickFrameTimer(ZunTimer &timer) {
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
    float &angle = previous.angle;
    angle = motion.angle;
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
    // The interpolation sample is reused as the radial mesh center.
    struct RadialMeshInput {
        float center[3];
        float radius;
        double radiusSquared;
    } radial;
    CoreMotionState *relativeMotion;
    if (relativePosition.duration != 0) {
        relativeMotion = &relative;
        const float *value = InterpolateVector(&relativePosition, radial.center);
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
        const float *value = InterpolateVector(&absolutePosition, radial.center);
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
    AnmManager *const &liveManager = g_AnmManager;

    AnmVm *animation = ResolveAnimation(animations[0], liveManager);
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
    float positionScratch[3];
    if (!(flags & 0x22U) && collisionProtection.current <= 0 && !(flags & 0x8000000U)) {
        if (collision != NULL) {
            collision(this);
        } else if (!(flags & 0x8000U)) {
            g_EnemyFramePlayer->CollideCircle(&motion.pos, (float)((double)hitbox[2] * 0.5));
        } else {
            AnmVm *main = AnmHelpers::ResolveVmIdPtr(&animations[0]);
            positionScratch[0] = 0.0f;
            positionScratch[1] = (float)((double)hitbox[3] * 0.5);
            positionScratch[2] = 0.0f;
            const float angle = EclRunNormalizeAngle((float)((double)main->unknown02C +
                (double)1.57079637050628662109375f));
            EclRunRotateVec2(reinterpret_cast<EclRunVec2 *>(positionScratch),
                reinterpret_cast<const EclRunVec2 *>(positionScratch), angle);
            positionScratch[0] = motion.pos.x + positionScratch[0];
            positionScratch[1] = motion.pos.y + positionScratch[1];
            positionScratch[2] = motion.pos.z + positionScratch[2];
            g_EnemyFramePlayer->CollideBox(reinterpret_cast<const CoreFloat3 *>(positionScratch), main->unknown02C, hitbox[2], hitbox[3]);
        }
    }

    if (!(g_EnemyFrameSupervisor->flags & 2U)) {
        AnmId *primary;
        RebindDirectionalAnimation(*this, animations[0], primary);
        FrameAnimationSlot live = { *primary };
        if (live.Lock(liveManager) != NULL && (AnmHelpers::ResolveVmIdPtr(&live.id)->flags & 0x40000000U)) {
            PublishMotionHeading(live.id, atan2f(current.vel.y, current.vel.x));
        }
    }
    AnmManager *animationManager;
    if (!(flags & 0x8000000U)) {
        for (int i = 0; i < 14; ++i) {
            AnmVm *child = ResolveAnimation(animations[i], liveManager);
            if (child == NULL) continue;
            const CoreFloat3 &origin = motion.pos;
            const CoreFloat3 &offset = animationOffsets[i];
            positionScratch[0] = offset.x + origin.x;
            const double &y = (double)origin.y;
            positionScratch[1] = (float)(y + offset.y);
            positionScratch[2] = origin.z + offset.z;
            if (animationParents[i] >= 0) {
                AnmVm *parent = ResolveAnimation(animations[animationParents[i]], liveManager);
                const ZunVec3 &secondary = parent->secondaryPosition;
                const double &local = (double)positionScratch[0];
                positionScratch[0] = (float)(local + secondary.x);
                positionScratch[1] = secondary.y + positionScratch[1];
                positionScratch[2] = secondary.z + positionScratch[2];
            }
            child->position.x = (float)((double)positionScratch[0] + 128.0 + 192.0);
            child->position.y = (float)((double)positionScratch[1] + 16.0);
            child->position.z = positionScratch[2];
            unsigned int &orientation = child->flags;
            const unsigned int before = orientation;
            if (before & 0x40000000U) {
                child->unknown02C = current.angle;
                orientation = before | 4U;
            }
        }
        animationManager = liveManager;
    } else {
        animationManager = liveManager;
        const CoreFloat3 &position = motion.pos;
        const AnmId *id = animations;
        int left = 14;
        do {
            AnmId sample;
            memcpy(&sample, id, sizeof(sample));
            AnmVm *child = animationManager->GetVmById(sample);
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
                        const EnemyFrameSpell *spell = g_EnemyFrameSpell;
                        if (!(spell->flags & 1U) || !(spell->flags & 0x10U)) {
                            low = ((spell->flags & 1U) && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 200) ||
                                  (!(spell->flags & 1U) && reinterpret_cast<const EciEnemy *>(vm)->displayHp < 900);
                        }
                    }
                    if (low) g_SoundManager.PlaySfxWithPan(0x24, current.pos.x);
                    else g_SoundManager.PlaySfxWithPan(0x23, current.pos.x);
                } else {
                    g_SoundManager.PlaySfxWithPan(sound, current.pos.x);
                }
            } else if (age.current % 4 == 0) {
                if (flags & 0x81000000U) {
                    const unsigned int spell = g_EnemyFrameSpell->flags;
                    const unsigned int activeSpell = spell & 1U;
                    if ((activeSpell == 0 || !(spell & 0x10U)) && IsAtFlashThreshold(vm, spell)) {
                        animation->secondaryColor = 0xFF0000FFU;
                        animation->flags = (animation->flags & 0xFFFDFFFFU) | 0x10000U;
                    }
                }
            } else {
                animation->flags &= 0xFFFCFFFFU;
            }
        } else {
            animation->flags &= 0xFFFCFFFFU;
            --flashTicks;
        }
    }

    if (mesh != NULL) {
        radial.radius = meshRadius;
        const float &radius = radial.radius;
        float phaseX, phaseY;
        memcpy(&phaseX, &meshPhaseX, sizeof(phaseX));
        memcpy(&phaseY, &meshPhaseY, sizeof(phaseY));
        struct MeshCursor {
            EndVec3 *point;
            EndMeshVert *draw;
        } cursor;
        cursor.point = mesh->positions;
        if (meshRadius < meshRadiusGoal)
            meshRadius = (float)((double)g_TimeScale * 2.0 + meshRadius);
        const float extent = (float)((double)radius * 2.0 + 40.0);
        unsigned int word;
        memcpy(&word, &motion.pos.x, sizeof(word));
        memcpy(radial.center + 1, &motion.pos.y, sizeof(float));
        memcpy(radial.center + 0, &word, sizeof(word));
        memcpy(radial.center + 2, &motion.pos.z, sizeof(float));
        mesh->SetRectangle((float)((double)radial.center[0] - radius - 20.0),
            (float)((double)radial.center[1] - radius - 20.0), extent, extent);
        const EnemyFrameMesh *__restrict dimensions = mesh;
        radial.center[0] = (float)((double)motion.pos.x + 128.0 + 192.0);
        radial.center[1] = (float)((double)motion.pos.y + 16.0);
        radial.center[2] = motion.pos.z;
        cursor.draw = dimensions->verts;
        int column = 0;
        if (dimensions->cols > 0) {
            do {
                int row = 0;
                if (MeshHasNextRow(*this, row)) {
                    radial.radiusSquared = (double)radius * radius;
                    do {
                        EndVec3 *base = cursor.point;
                        EndMeshVert *vertex = cursor.draw;
                        const CoreFloat3 measured = {
                            base->x - radial.center[0], base->y - radial.center[1], base->z - radial.center[2],
                        };
                        memcpy(positionScratch + 0, &measured.x, sizeof(float));
                        memcpy(positionScratch + 1, &measured.y, sizeof(float));
                        memcpy(positionScratch + 2, &measured.z, sizeof(float));
                        const double &radiusSquared = radial.radiusSquared;
                        const float distanceSquared = measured.x * measured.x + measured.y * measured.y;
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
                            CoreFloat3 *const vector = reinterpret_cast<CoreFloat3 *>(positionScratch);
                            D3DXVec3Normalize(vector, vector);
                            positionScratch[0] = displacement * positionScratch[0];
                            positionScratch[1] = displacement * positionScratch[1];
                            positionScratch[2] = displacement * positionScratch[2];
                            const float sx = sinf(phaseX);
                            positionScratch[0] = (float)((double)(sx * weight) * 8.0 + positionScratch[0]);
                            const float sy = sinf(phaseY);
                            positionScratch[1] = (float)((double)(sy * weight) * 8.0 + positionScratch[1]);
                            const double &offsetX = (double)positionScratch[0];
                            vertex->pos.x = (float)(offsetX + vertex->pos.x);
                            const double &offsetY = (double)positionScratch[1];
                            vertex->pos.y = (float)(offsetY + vertex->pos.y);
                            vertex->pos.z = 0.0f;
                            base->z = 0.0f;
                        } else {
                            reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;
                        }
                        phaseX = EclRunNormalizeAngle((float)((double)phaseX + (double)0.098174773156642913818359375f));
                        phaseY = EclRunNormalizeAngle((float)((double)phaseY - (double)0.0490873865783214569091796875f));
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
                        ++row;
                        const MeshCursor next = { base + 1, vertex + 1 };
                        cursor = next;
                    } while (MeshHasNextRow(*this, row));
                }
            } while (++column < mesh->cols);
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
