#include "CardEffectCallbacks.hpp"
#include "BulletHelpers.hpp"
#include "BulletLaunchViews.hpp"
#include "CardIceHelpers.hpp"
#include "CleanBatchJ.hpp"
#include "FreezeBulletVm.hpp"
#include "FreezeManagerGrid.hpp"
#include "FreezeMaskGrid.hpp"
#include "FreezePulseStart.hpp"
#include "GuiVmActions.hpp"
#include "OpusWave02.hpp"
#include "OpusWave16.hpp"
#include "PlayerUpdate.hpp"
#include "ReplayInitBatch.hpp"
#include "SoundManager.hpp"
#include "Supervisor.hpp"
#include <string.h>

namespace th128 {

// Data bindings are owned by the game image, not by this update routine.
extern unsigned int g_FreezeCircle10[21];
extern unsigned int g_FreezeCircle12[25];
extern unsigned int g_FreezeCircle16[33];
extern unsigned int g_FreezeCircle24[49 * 2];
extern unsigned int g_FreezeCircle32[65 * 2];
extern GuiVmActionState *g_FreezeGui;

struct FreezeSweepPoint : ZunVec3 {
    void SetPolar(float angle, float distance);
};

// 0x00410D80: the original FSINCOS writes XY and leaves Z unchanged.
__declspec(noinline) void FreezeSweepPoint::SetPolar(float angle, float distance)
{
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul distance
        fstp dword ptr [eax]
        fmul distance
        fstp dword ptr [eax + 4]
    }
}

namespace {

struct FreezeBulletDefinition {
    unsigned char unknown000[0x118];
    int freezePolicy;
};

struct FreezeBullet {
    unsigned int flags;
    int cooldown;
    FreezeCloneSource animation;
    AnmVm shadow;
    ZunVec3 position;
    unsigned char unknown9E4[0x9F8 - 0x9E4];
    float hitRadius, otherHitExtent, freezeRadius;
    unsigned char unknownA04[0x1198 - 0xA04];
    ZunTimer lifetime;
    FreezeBulletDefinition *definition;
    unsigned char unknown11B0[8];
};

struct FreezeLaser {
    unsigned char unknown000[8];
    FreezeLaser *next;
    int state;
    int freezeExclusion;
    unsigned char unknown014[0x50 - 0x14];
    ZunVec3 position;
    unsigned char unknown05C[0x68 - 0x5C];
    float angle, length;
};

struct FreezeUpdateView : FreezeTrackedAreaManager {
    EnemyWorldAnimationResource *worldResource;
    unsigned char unknown65DE0[4];
    unsigned int maskBits[0x1500];
    int frozenPixelCount;
    ZunTimer hudTimer;
    unsigned int flags;
    int storedGauge;
    int bonus;
    float hudPercent;
    int fadeTimer;
    AnmId rankUpVm;
    float lastPercent;
    int pulseActive;
};

typedef char FreezeBulletPosition[(offsetof(FreezeBullet, position) == 0x9D8) ? 1 : -1];
typedef char FreezeBulletRadius[(offsetof(FreezeBullet, freezeRadius) == 0xA00) ? 1 : -1];
typedef char FreezeBulletDef[(offsetof(FreezeBullet, definition) == 0x11AC) ? 1 : -1];
typedef char FreezeBulletSize[(sizeof(FreezeBullet) == 0x11B8) ? 1 : -1];
typedef char FreezeUpdateMask[(offsetof(FreezeUpdateView, maskBits) == 0x65DE4) ? 1 : -1];
typedef char FreezeUpdateTimer[(offsetof(FreezeUpdateView, hudTimer) == 0x6B1E8) ? 1 : -1];
typedef char FreezeUpdateFlags[(offsetof(FreezeUpdateView, flags) == 0x6B1FC) ? 1 : -1];
typedef char FreezeUpdateEnd[(sizeof(FreezeUpdateView) == 0x6B21C) ? 1 : -1];

inline void ResetFreezeTimer(ZunTimer &timer)
{
    timer.Initialize();
    timer.current = 0;
    timer.currentF = 0.0f;
    timer.previous = -1;
}

inline void AgeFreezeTimer(ZunTimer &timer, float frames)
{
    timer.previous = timer.current;
    float *speed = timer.gameSpeed;
    if (*speed > (double)0.99f && *speed < 1.01f) {
        timer.currentF -= frames;
    } else {
        const float scaled = (float)((double)*speed * (double)frames);
        float step;
        memcpy(&step, &scaled, sizeof(step));
        timer.currentF -= step;
    }
    timer.current = (int)timer.currentF;
}

// The original invokes the leaf operations inline in Update.
inline void CheckFreezeEnd()
{
    CardFreezeMini *freeze = g_CardFreezeMini;
    if (freeze->flags7C & 1U) {
        if (freeze->timer28 >= 60) {
            freeze->flags7C &= ~0x44U;
        } else if (g_CardBombMini->active != 0) {
            freeze->flags7C |= 0x40U;
        }
    }
}

inline AnmVm *FindFreezeVm(AnmId id)
{
    if (id.id != 0) {
        AnmManager *manager = g_AnmManager;
        for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
        for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
    }
    return 0;
}

inline AnmVm *ResolveFreezeVm(AnmId *id)
{
    AnmVm *vm = FindFreezeVm(*id);
    if (vm == 0)
        id->id = 0;
    return vm;
}

__forceinline bool BulletOverlapsFreezeArea(FreezeTrackedAreaManager *manager,
    const FreezeBullet &bullet, int x, int y)
{
    return FindFreezeCellOverlap(manager, x, y, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x - 1, y - 1, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x, y - 1, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x + 1, y - 1, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x - 1, y, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x + 1, y, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x - 1, y + 1, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x, y + 1, &bullet.position, bullet.hitRadius) ||
        FindFreezeCellOverlap(manager, x + 1, y + 1, &bullet.position, bullet.hitRadius);
}

} // namespace

int CardEffectCalcView::Update()
{
    FreezeUpdateView *manager = reinterpret_cast<FreezeUpdateView *>(this);
    FreezePulse *const pulses = reinterpret_cast<FreezePulseStartManager *>(this)->pulses;
    FreezeMaskGrid *mask = reinterpret_cast<FreezeMaskGrid *>(this);
    int x, y;
    FreezePulse *pulse = pulses;
    for (int i = 0; i < 2; ++i, ++pulse) {
        if (pulse->active != 0 && pulse->Update() != 0)
            goto scanLasers;
    }

    {
        FreezeBullet *cursor = reinterpret_cast<FreezeBullet *>(g_CardBulletMgr->pool);
        FreezeBullet *nextSlot;
        for (int remaining = 2000; remaining != 0; cursor = nextSlot, --remaining) {
            FreezeBullet *const bullet = cursor;
            nextSlot = bullet + 1;
            if ((bullet->flags & 1U) == 0)
                continue;
            const unsigned int force = (manager->flags >> 2) & 1;
            if (!force) {
                const int policy = bullet->definition->freezePolicy;
                if (policy == 1 || (policy == 2 && bullet->lifetime.current < 60))
                    continue;
            }

            const ZunVec3 *point = &bullet->position;
            x = (int)((point->x + 192.0) / 48.0);
            y = (int)(bullet->position.y / (double)44.8f);
            if ((unsigned int)x > 7 || (unsigned int)y > 9)
                continue;
            if (!force && !BulletOverlapsFreezeArea(manager, *bullet, x, y))
                continue;

            const float freezeRadius = bullet->freezeRadius;
            FreezeTrackedArea *area = manager->Create(point, freezeRadius, 200, 0);
            area->primaryVm.id = bullet->animation.CloneFreezeBulletVm().id;
            reinterpret_cast<BulletItemMini *>(bullet)->ResetTimersAndClearFlag0();
            g_SoundManager.PlaySfxWithPan(69, area->position.x);
            CheckFreezeEnd();

            const CoreFloat3 *areaPos = reinterpret_cast<const CoreFloat3 *>(&area->position);
            if (bullet->freezeRadius <= 10.1f) {
                mask->AddMask(point, g_FreezeCircle10, 21, 1);
                area->secondaryVm = manager->worldResource->Create(23, 1, areaPos);
                area->counter = 1;
            } else if (bullet->freezeRadius <= 12.1f) {
                mask->AddMask(point, g_FreezeCircle12, 25, 1);
                unsigned int &destination = area->secondaryVm.id;
                const unsigned int secondary = manager->worldResource->Create(23, 1, areaPos).id;
                area->counter = 2;
                destination = secondary;
            } else if (bullet->freezeRadius <= 16.1f) {
                mask->AddMask(point, g_FreezeCircle16, 33, 1);
                unsigned int &destination = area->secondaryVm.id;
                const unsigned int secondary = manager->worldResource->Create(23, 1, areaPos).id;
                area->counter = 3;
                destination = secondary;
            } else if (bullet->freezeRadius <= 24.1f) {
                mask->AddMask(point, g_FreezeCircle24, 49, 2);
                EnemyWorldAnimationResource &resource = *manager->worldResource;
                unsigned int &destination = area->secondaryVm.id;
                const unsigned int secondary = resource.Create(23, 0, areaPos).id;
                area->counter = 4;
                destination = secondary;
            } else {
                mask->AddMask(point, g_FreezeCircle32, 65, 2);
                unsigned int &destination = area->secondaryVm.id;
                const unsigned int secondary = manager->worldResource->Create(23, 0, areaPos).id;
                area->counter = 5;
                destination = secondary;
            }
        }
    }

scanLasers:
    manager->flags &= ~4U;
    CardLaserMgrMini *lasers = g_CardLaserMgr;
    lasers->cur = lasers->head;
    CardLaserNode *cursor = lasers->cur;
    while (cursor != 0) {
        FreezeLaser *laser = reinterpret_cast<FreezeLaser *>(cursor);
        if (laser->freezeExclusion == 0) {
            FreezeSweepPoint sample, delta;
            sample.SetPolar(laser->angle, laser->length);
            sample.z = 0.0f;
            sample.x += laser->position.x;
            sample.y += laser->position.y;
            float distance = 0.0f;
            delta.SetPolar(laser->angle, 32.0f);
            delta.z = 0.0f;

            if (0.0 < laser->length) do {
                x = (int)((sample.x + 192.0) / 48.0);
                y = (int)(sample.y / (double)44.8f);
                if ((unsigned int)x > 7 || y < 0 || y >= 10)
                    break;

                FreezeTrackedArea *area;
                if ((area = FindFreezeCellOverlap(manager, x, y, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x - 1, y - 1, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x, y - 1, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x + 1, y - 1, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x - 1, y, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x + 1, y, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x - 1, y + 1, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x, y + 1, &sample, 12.0f)) != 0 ||
                    (area = FindFreezeCellOverlap(manager, x + 1, y + 1, &sample, 12.0f)) != 0) {
                    g_SoundManager.PlaySfxWithPan(28, sample.x);
                    if (area->kind == 0) {
                        ResetFreezeTimer(area->timer);
                        switch (area->counter) {
                        case 1: mask->ClearMask(&area->position, g_FreezeCircle10, 21, 1); break;
                        case 2: mask->ClearMask(&area->position, g_FreezeCircle12, 25, 1); break;
                        case 3: mask->ClearMask(&area->position, g_FreezeCircle16, 33, 1); break;
                        case 4: mask->ClearMask(&area->position, g_FreezeCircle24, 49, 2); break;
                        case 5: mask->ClearMask(&area->position, g_FreezeCircle32, 65, 2); break;
                        }
                        const ZunVec3 &playerPos = reinterpret_cast<PlayerUpdateState *>(g_CardPlayerMini)->position;
                        const double dy = (double)playerPos.y - area->position.y;
                        const double dx = (double)playerPos.x - area->position.x;
                        const float distanceSquared = (float)(dx * dx + dy * dy);
                        if (distanceSquared >= 1024.0f) {
                            EnemyShooter shooter;
                            memset(&shooter, 0, sizeof(shooter));
                            shooter.field374 = -1;
                            shooter.type = 0;
                            shooter.color = 12;
                            memcpy(&shooter.position, &area->position, sizeof(shooter.position));
                            const float signedRandom = Ow16RandSigned();
                            shooter.ways = 1;
                            shooter.layers = 1;
                            shooter.commands[0].operand[0] = 1;
                            shooter.commands[0].type = 2;
                            shooter.commands[1].asyncFlag = 0;
                            shooter.commands[1].operand[0] = 60;
                            shooter.commands[1].type = 4;
                            shooter.angle1 = (float)(signedRandom * (double)3.1415927f);
                            shooter.speed1 = 2.0f;
                            shooter.commands[1].r = -1.0f / 60.0f;
                            shooter.commands[1].s = -999.0f;
                            ShootEnemyVolley(&shooter);
                        }
                    } else {
                        if (pulses[0].timer.current < 40)
                            break;
                        ResetFreezeTimer(area->timer);
                        AnmVm *vm = FindFreezeVm(pulses[0].vmId);
                        if (vm != 0) {
                            if (vm->stopCallback != 0)
                                vm->stopCallback(vm, 1);
                            vm->currentFrame = 1;
                            if (vm->childNode.previous == 0) {
                                for (AnmVmListNode *node = vm->childNode.next; node != 0; node = node->next) {
                                    AnmVm *child = node->vm;
                                    if (child->stopCallback != 0)
                                        child->stopCallback(child, 1);
                                    child->currentFrame = 1;
                                }
                            }
                        }
                    }
                    area->Clear();
                    break;
                }

                sample += delta;
                distance += 32.0f;
            } while (distance < laser->length);
        }
        // The handlers can change the published list cursor.
        CardLaserMgrMini *currentLasers = g_CardLaserMgr;
        CardLaserNode *current = currentLasers->cur;
        if (current == 0)
            break;
        cursor = current->next;
        currentLasers->cur = cursor;
    }

    const float frameStep = 1.0f;
    int survivingAreas = 0;
    BombTrackedCell *cell = reinterpret_cast<BombTrackedGrid *>(manager)->cells;
    for (int columns = 8; columns != 0; --columns) {
        for (int rows = 10; rows != 0; --rows, ++cell) {
            for (BombTrackedNode *node = cell->head; node != 0;) {
                FreezeTrackedArea *area = static_cast<FreezeTrackedArea *>(node);
                BombTrackedNode *const next = node->next;
                AgeFreezeTimer(area->timer, frameStep);
                if (area->phaseTimer.current > 0)
                    AgeFreezeTimer(area->phaseTimer, frameStep);
                if (area->timer.current <= 0) {
                    if (area->kind == 0) {
                        EnemyWorldAnimationResource *bulletResource =
                            reinterpret_cast<EnemyWorldAnimationResource *>(g_BulletManagerMini->anm);
                        bulletResource->Create(23, 375, reinterpret_cast<const CoreFloat3 *>(&area->position));
                        reinterpret_cast<EnemyDropPosition *>(&area->position)->CreateItem(9, 0.0f, 0.0f);
                    }
                    area->Clear();
                } else {
                    ++survivingAreas;
                }
                node = next;
            }
        }
    }

    if (survivingAreas == 0 && manager->pulseActive == 1) {
        const int pixels = (int)CbjCountIceBits(reinterpret_cast<CbjIceGrid *>(this));
        manager->frozenPixelCount = pixels;
        Ow2Gauge *rank = reinterpret_cast<Ow2Gauge *>(&g_RibGameState);
        const int oldRank = rank->GetRank();
        const float percent = (float)(pixels / 172032.0 * 100.0);
        manager->lastPercent = percent;
        g_RibGameState.floatA0 += percent;
        const int newRank = rank->GetRank();
        if (newRank > oldRank) {
            const PlayerUpdateState &player = *reinterpret_cast<const PlayerUpdateState *>(g_CardPlayerMini);
            struct NoticeRequest {
                const CoreFloat3 *position;
                EnemyWorldAnimationResource *resource;
            };
            const NoticeRequest notice = {
                reinterpret_cast<const CoreFloat3 *>(&player.position),
                reinterpret_cast<EnemyWorldAnimationResource *>(player.resource)
            };
            manager->rankUpVm.id = notice.resource->Create(23, newRank * 3 + 24, notice.position).id;
            g_SoundManager.PlaySfx(13);
            const int level = rank->GetRank();
            AnmId *slot = &g_FreezeGui->playerVm;
            AnmVm *vm = FindFreezeVm(*slot);
            if (vm != 0) {
                vm->flags |= 0x20000000U;
                if (vm->childNode.previous == 0) {
                    for (AnmVmListNode *node = vm->childNode.next; node != 0; node = node->next)
                        node->vm->flags |= 0x20000000U;
                }
            }
            slot->id = 0;
            AnmResource *badgeResource = reinterpret_cast<PlayerUpdateState *>(g_CardPlayerMini)->resource;
            const int badgeScript = level * 3 + 26;
            g_Supervisor.EnterCriticalSection(9);
            ++badgeResource->activeVmCount;
            AnmVm *badge = AllocateAnmVm();
            const ZunVec3 origin = {0.0f, 0.0f, 0.0f};
            badge->stateFlags |= 2U;
            badge->scriptState = 23;
            badge->position = origin;
            badgeResource->BindVmScript(badge, badgeScript);

            AnmManager *anm = g_AnmManager;
            AnmVmListNode *node = &badge->managerNode;
            node->vm = badge;
            node->next = 0;
            node->previous = 0;
            if (anm->worldVms == 0) {
                anm->worldVms = node;
            } else {
                AnmVmListNode *tail = anm->worldVmsTail;
                if (tail->next != 0) {
                    node->next = tail->next;
                    tail->next->previous = node;
                }
                tail->next = node;
                node->previous = tail;
            }
            anm->worldVmsTail = node;
            ++anm->nextVmId;
            if (anm->nextVmId == 0)
                ++g_AnmManager->nextVmId;
            badge->id = anm->nextVmId;
            const AnmId badgeId = {anm->nextVmId};
            g_Supervisor.LeaveCriticalSection(9);
            *slot = badgeId;
        }

        if (manager->storedGauge <= 10000) {
            const float &lastPercent = manager->lastPercent;
            if (lastPercent <= 10.0f) {
                AdjustPlayerBombGauge((int)(lastPercent * 50.0));
            } else if (lastPercent <= 30.0) {
                AdjustPlayerBombGauge(500 - (int)((lastPercent - 10.0) * -25.0));
            } else {
                AdjustPlayerBombGauge(2000);
            }
        }

        const float &playerY = reinterpret_cast<PlayerUpdateState *>(g_CardPlayerMini)->position.y;
        if (playerY > 128.0f && playerY < 192.0f)
            manager->flags |= 2U;
        else
            manager->flags &= ~2U;
        memset(manager->maskBits, 0, sizeof(manager->maskBits));
        manager->flags |= 1U;
        manager->pulseActive = 0;
        ZunTimer &hud = manager->hudTimer;
        ResetFreezeTimer(hud);

        const float hudPercent = (float)(manager->frozenPixelCount / 172032.0 * 100.0);
        manager->hudPercent = hudPercent;
        const int hundredths = (int)(hudPercent * 100.0);
        int bonus;
        if (hundredths < 1000)
            bonus = hundredths * 10;
        else if (hundredths < 2000)
            bonus = 10000 + (hundredths - 1000) * 30;
        else if (hundredths < 4000)
            bonus = 40000 + (hundredths - 2000) * 60;
        else if (hundredths < 6000)
            bonus = (hundredths - 2400) * 100;
        else
            bonus = (hundredths * 5 - 18750) * 32;
        manager->bonus = bonus;
        g_RibGameState.score += bonus / 10;
        if (g_RibGameState.score >= 1000000000)
            g_RibGameState.score = 999999999;
        hud.Initialize();
        hud.current = 16;
        hud.currentF = 16.0f;
        hud.previous = 15;
        manager->flags &= ~8U;
    }

    AnmVm *rankUpVm = ResolveFreezeVm(&manager->rankUpVm);
    if (rankUpVm != 0) {
        // The target resolves the ID again before publishing the new position.
        rankUpVm = FindFreezeVm(manager->rankUpVm);
        if (rankUpVm != 0) {
            const ZunVec3 &playerPos = reinterpret_cast<PlayerUpdateState *>(g_CardPlayerMini)->position;
            rankUpVm->position.x = (float)(playerPos.x + 128.0 + 192.0);
            rankUpVm->position.y = (float)(playerPos.y + 16.0);
            rankUpVm->position.z = playerPos.z;
        }
    } else {
        manager->rankUpVm.id = 0;
    }

    const PlayerUpdateState *const player = reinterpret_cast<const PlayerUpdateState *>(g_CardPlayerMini);
    if ((manager->flags & 1U) != 0) {
        ZunTimer &timer = manager->hudTimer;
        if (timer.current >= 120)
            manager->flags &= ~1U;
        unsigned int flags = manager->flags;
        if ((flags & 8U) == 0) {
            if (!(player->position.y < 224.0))
                goto tickHudTimer;
            flags |= 8U;
        } else {
            if (!(player->position.y > 256.0f))
                goto tickHudTimer;
            flags &= ~8U;
        }
        manager->fadeTimer = 0;
        manager->flags = flags;

    tickHudTimer:
        timer.previous = timer.current;
        float *speed = timer.gameSpeed;
        if (*speed > (double)0.99f && *speed < 1.01f) {
            ++timer.current;
            timer.currentF += frameStep;
            ++manager->fadeTimer;
            return 1;
        }
        const float &elapsed = timer.currentF;
        const float next = *timer.gameSpeed + elapsed;
        timer.currentF = next;
        timer.current = (int)next;
        ++manager->fadeTimer;
        return 1;
    }
    return 1;
}

} // namespace th128
