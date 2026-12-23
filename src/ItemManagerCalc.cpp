#include <string.h>
#include "ItemLaserHelpers.hpp"
#include "ItemWave1.hpp"
#include "AnmResource.hpp"
#include "CardActivityViews.hpp"
#include "CardInfActions.hpp"
#include "CleanBatchM.hpp"
#include "EnemyDropHelpers.hpp"
#include "GameThreadHelpers.hpp"
#include "GuiBombPieces.hpp"
#include "GuiScoreRewards.hpp"
#include "MotionPopupHelpers.hpp"
#include "OpusWave07.hpp"
#include "OpusWave08.hpp"
#include "PlayerStageReset.hpp"
#include "SoundManager.hpp"

// This is the same two-lane velocity type used by EnemyItem.cpp.
namespace th128 {
struct EnemyItemVelocity {
    float x, y;
    void FromAngle(float angle, float speed);
};

void EnemyItemVelocity::FromAngle(float angle, float speed) {
    // 0x0042997A..0x00429989: one FSINCOS, with each result scaled
    // in extended precision before its float store.
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul speed
        fstp dword ptr [eax]
        fmul speed
        fstp dword ptr [eax + 4]
    }
}
}

extern unsigned int g_GdInput210;

namespace {
using namespace th128;

struct ItemCalcEntry {
    AnmVm animation, shadow;
    AnmId markerVm;
    ZunVec3 position;
    EnemyItemVelocity velocity;
    float velocityZ, unknown9EC;
    ZunTimer age;
    unsigned char unknownA04[0x14];
    int state, kind, collectionKind;
    float homingSpeed;
    int releaseDelay;
    unsigned char unknownA2C[0x14];
};

struct ItemCalcPool {
    unsigned char header[0x14];
    ItemCalcEntry entries[716];
    int activeCount, specialCursor, specialCount;
};

struct ItemPickupBounds {
    ZunVec3 minimum, maximum;
};

struct ItemHomingParameters {
    unsigned char unknown000[8];
    float speed;
};

struct ItemPickupPlayer {
    unsigned char unknown000[0xED0];
    float y;
    unsigned char unknownED4[0xF78 - 0xED4];
    int state;
    ItemHomingParameters *homing;
    unsigned char unknownF80[0x43934 - 0xF80];
    ItemPickupBounds collect, focused, unfocused;
};

struct ItemPickupGui {
    unsigned char unknown000[0x5A1C];
    int autoCollect;
};

static_assert(sizeof(ItemCalcEntry) == 0xA40 && offsetof(ItemCalcEntry, state) == 0xA18 &&
    offsetof(ItemCalcEntry, markerVm) == 0x9D0 && offsetof(ItemCalcEntry, age) == 0x9F0,
    "item calc slot");
static_assert(offsetof(ItemCalcPool, activeCount) == 0x1CAB14 &&
    offsetof(ItemCalcPool, specialCount) == 0x1CAB1C, "item calc counters");
static_assert(offsetof(ItemPickupPlayer, focused) == 0x4394C &&
    offsetof(ItemPickupPlayer, unfocused) == 0x43964, "player pickup rectangles");

inline ItemPickupPlayer *PickupPlayer() {
    return reinterpret_cast<ItemPickupPlayer *>(g_PlayerStageReset);
}

__forceinline int Remainder(int value, const int &unit) {
    return value % unit;
}

inline void AdjustPickupRank(int delta) {
    g_Il4B4D30 += delta;
    if (g_Il4B4D30 > 1024)
        g_Il4B4D30 = 1024;
    else if (g_Il4B4D30 < -1024)
        g_Il4B4D30 = -1024;
}
}

__declspec(noinline) int __stdcall IlItemMgrCalc(IlItemMgr *manager) {
    ItemCalcPool *pool = reinterpret_cast<ItemCalcPool *>(manager);
    ItemPickupPlayer *player = PickupPlayer();
    ItemCalcEntry *slot = pool->entries;
    pool->specialCount = 0;
    pool->activeCount = 0;
    for (int i = 0; i < 716; ++i, ++slot) {
        ItemCalcEntry &item = *slot;
        const int state = item.state;
        if (state == 0)
            continue;
        if (state == 5) {
            if (--item.releaseDelay < 0) {
                const int script = item.kind + 232;
                item.state = 2;
                AnmResource *resource = g_CardEffectResources->resource;
                item.animation.ResetForReuse();
                item.animation.unknown4CC[4] = 16;
                item.animation.unknown4CC[5] = 16;
                resource->BindVmScript(&item.animation, script);
                player = PickupPlayer();
            }
            continue;
        }
        if (state == 1) {
            if (player->state != 2 && player->state != 4) {
                if (item.age.current < 40 && !(player->y < 128.0f))
                    goto CheckCollectionGate;
                if (player->y < 128.0f)
                    goto StartHoming;
            }
        CheckCollectionGate:
            if (reinterpret_cast<ItemPickupGui *>(g_DropGui)->autoCollect != 0) {
            StartHoming:
                item.homingSpeed = player->homing->speed;
                item.state = 3;
                goto ContinueHoming;
            }
            const ZunVec3 step = {item.velocity.x * g_TimeScale,
                item.velocity.y * g_TimeScale, item.velocityZ * g_TimeScale};
            item.position += step;
            item.velocity.y = (float)(item.velocity.y + g_TimeScale * (double)0.03f);
            if (item.velocity.y >= 0.0f)
                item.velocity.x = 0.0f;
            if (item.velocity.y > 2.0f)
                item.velocity.y = 2.0f;
            if (item.position.y > 472.0) {
                item.state = 0;
                continue;
            }
        } else if (state == 2) {
            const ZunVec3 step = {item.velocity.x * g_TimeScale,
                item.velocity.y * g_TimeScale, item.velocityZ * g_TimeScale};
            item.position += step;
            item.velocity.y = (float)(item.velocity.y + g_TimeScale * (double)0.03f);
            if (item.velocity.y >= 0.0f) {
                item.homingSpeed = player->homing->speed;
                item.state = 3;
                goto ContinueHoming;
            }
            if (item.position.y > 472.0) {
                item.state = 0;
                int rank;
                memcpy(&rank, &g_Il4B4D30, sizeof(rank));
                rank -= 4;
                g_Il4B4D30 = rank;
                if (g_Il4B4D30 > 1024)
                    g_Il4B4D30 = 1024;
                else if (g_Il4B4D30 < -1024)
                    g_Il4B4D30 = -1024;
                continue;
            }
        } else if (state == 3) {
        ContinueHoming:
            const float angle = Ow7AngleFromPointToPlayer(reinterpret_cast<const Ow7Vec2 *>(&item.position));
            item.velocity.FromAngle(angle, item.homingSpeed);
            const ZunVec3 step = {item.velocity.x * g_TimeScale,
                item.velocity.y * g_TimeScale, item.velocityZ * g_TimeScale};
            item.position += step;
            if (item.homingSpeed < 12.0f)
                item.homingSpeed = (float)(item.homingSpeed + (double)0.2f);
            if (PickupPlayer()->state == 4)
                goto ReleaseHoming;
            goto ReloadPlayer;
        } else if (state == 4) {
            {
                const float angle = Ow7AngleFromPointToPlayer(reinterpret_cast<const Ow7Vec2 *>(&item.position));
                item.velocity.FromAngle(angle, item.homingSpeed);
                const ZunVec3 step = {item.velocity.x * g_TimeScale,
                    item.velocity.y * g_TimeScale, item.velocityZ * g_TimeScale};
                item.position += step;
                if (item.homingSpeed < 12.0f)
                    item.homingSpeed = (float)(item.homingSpeed + (double)0.2f);
            }
            if (PickupPlayer()->state == 4) {
            ReleaseHoming:
                item.state = 1;
                item.velocity.x = 0.0f;
                item.velocity.y = 0.0f;
            }
        ReloadPlayer:
            memcpy(&player, &g_PlayerStageReset, sizeof(player));
        }

        if (player->state != 2) {
            const ZunVec3 extent = {0.0f, 0.0f, 0.0f};
            const ItemPickupBounds point = {
                {item.position.x - extent.x, item.position.y - extent.y, item.position.z - extent.z},
                {item.position.x + extent.x, item.position.y + extent.y, item.position.z + extent.z}
            };
            // The x87 branches reject separation, not unordered coordinates.
            if (!(player->collect.minimum.x > point.maximum.x ||
                player->collect.minimum.y > point.maximum.y ||
                player->collect.maximum.x < point.minimum.x ||
                player->collect.maximum.y < point.minimum.y)) {
                const int kind = item.kind;
                switch (kind) {
                case 8:
                    if (g_PlayerOptionGauge.GetRank() >= g_Il4B4D34) {
                        IlAddPowerClamped(100.0f);
                        ShowNumericPopup(&item.position, 100, 0xFF40FF40u);
                        g_SoundManager.PlaySfxWithPan(13, item.position.x);
                    }
                    int neededGraze;
                    memcpy(&neededGraze, &g_Il4B4D34, sizeof(neededGraze));
                    if (GtAddGrazeOrPoints(neededGraze)) {
                        reinterpret_cast<PlayerStageResetState *>(player)->RebuildOptions();
                        ShowNumericPopup(&item.position, -1, 0xFFFFFF40u);
                        g_SoundManager.PlaySfxWithPan(13, item.position.x);
                        AdjustPickupRank(12);
                    }
                    break;
                case 1:
                    reinterpret_cast<Iw1Item *>(&item)->CollectPoint();
                    break;
                case 3:
                    if (g_PlayerOptionGauge.GetRank() >= g_Il4B4D34) {
                        IlAddPowerClamped(200.0f);
                        ShowNumericPopup(&item.position, 200, 0xFF40FF40u);
                        g_SoundManager.PlaySfxWithPan(13, item.position.x);
                    }
                    if (GtAddGrazeOrPoints(g_Il4B4D38)) {
                        reinterpret_cast<PlayerStageResetState *>(player)->RebuildOptions();
                        g_SoundManager.PlaySfxWithPan(13, item.position.x);
                        ShowNumericPopup(&item.position, -1, 0xFFFFFF40u);
                        AdjustPickupRank(24);
                    }
                    break;
                case 2:
                case 4: {
                    const float playerY = player->y;
                    if (!(playerY <= 128.0f) && item.state != 3) {
                        const int value = g_Il4B4CDC / 100;
                        const int remainder = Remainder(value, 10);
                        const int falloff = (remainder - value) * 3 / 4;
                        const int correction = falloff * ((int)playerY - 128) / 450;
                        const int scaled = (value - remainder) * 3 / 4;
                        int score = (correction + scaled) / 10 * 10;
                        if (score <= 0) score = 10;
                        if (kind == 4) score *= 4;
                        ShowNumericPopup(&item.position, score, -1);
                        CardInfActions::AddScore(score);
                    } else {
                        const int value = g_Il4B4CDC / 100;
                        int score = (value - Remainder(value, 10)) / 10 * 10;
                        if (score <= 0) score = 10;
                        if (kind == 4) score *= 4;
                        ShowNumericPopup(&item.position, score, 0xFFFFFF00u);
                        CardInfActions::AddScore(score);
                    }
                    break;
                }
                case 6:
                    g_GuiRewardState.AddLife();
                    AdjustPickupRank(256);
                    break;
                case 5:
                    AddTwoBombPieces();
                    AdjustPickupRank(256);
                    break;
                case 7:
                    Ow8AddBomb();
                    AdjustPickupRank(256);
                    break;
                case 9:
                    CbmAddPower(1);
                    CardInfActions::AddScore(10);
                    break;
                }
                item.state = 0;
                g_SoundManager.PlaySfxWithPan(0x26, item.position.x);
                g_AnmManager->StopVmById(item.markerVm, 1);
                player = PickupPlayer();
                continue;
            }
            if (item.state != 4 && item.state != 3) {
                if ((g_GdInput210 & 8) != 0 && !(player->focused.minimum.x > point.maximum.x ||
                        player->focused.minimum.y > point.maximum.y ||
                        player->focused.maximum.x < point.minimum.x ||
                        player->focused.maximum.y < point.minimum.y) ||
                    (g_GdInput210 & 8) == 0 && !(player->unfocused.minimum.x > point.maximum.x ||
                        player->unfocused.minimum.y > point.maximum.y ||
                        player->unfocused.maximum.x < point.minimum.x ||
                        player->unfocused.maximum.y < point.minimum.y)) {
                    item.state = 4;
                    item.homingSpeed = (float)(player->homing->speed / 3.0);
                }
            }
        }
        if ((item.animation.flags & 1u) != 0) {
            item.animation.Update();
            player = PickupPlayer();
        }
        if ((item.shadow.flags & 1u) != 0) {
            item.shadow.Update();
            player = PickupPlayer();
        }
        const AnmId marker = item.markerVm;
        if (marker.id != 0) {
            AnmVm *vm = g_AnmManager->GetVmById(marker);
            if (vm != NULL) {
                vm->position.x = (float)(item.position.x + 128.0 + 192.0);
                vm->position.y = (float)(item.position.y + 16.0);
                vm->position.z = item.position.z;
            }
        }
        item.age.previous = item.age.current;
        if (*item.age.gameSpeed > (double)0.99f && *item.age.gameSpeed < 1.01f) {
            ++item.age.current;
            item.age.currentF = (float)(item.age.currentF + 1.0);
        } else {
            item.age.currentF += *item.age.gameSpeed;
            item.age.current = (int)item.age.currentF;
        }
        ++pool->activeCount;
        continue;
    }
    return 1;
}
