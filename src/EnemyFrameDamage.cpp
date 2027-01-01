// Partial player views from the original JP v1.00a damage owners.
// 0x0043EB20 shot hit and 0x0043FBF0 frame damage collector.
#include "EnemyFrame.hpp"
#include "AnmHelpers.hpp"
#include "CardActivityViews.hpp"
#include "CleanBatchM.hpp"
#include "GuiScreenPosition.hpp"
#include "InterpBatch1.hpp"
#include "OpusWave09.hpp"
#include "PlayerReplayHelpers.hpp"
#include "SoundManager.hpp"
#include <math.h>
#include <string.h>

namespace th128 {
struct DamagePlayerView;
struct DamageShot;
struct DamageShotDefinition {
    unsigned char unknown00[0x1D];
    signed char type;
    unsigned char unknown1E[2];
    short script;
    unsigned char unknown22[0x0E];
    int (__fastcall *onHit)(DamagePlayerView *, DamageShot *, const CoreFloat3 *);
};
struct DamageShot {
    ZunTimer timer;
    GuiGamePosition position;
    unsigned char unknown20[0x0C];
    CoreFloat3 velocity;
    unsigned char unknown38[0x10];
    int state;
    AnmId animation;
    unsigned char unknown50[8];
    int hit, animationStopped, damage;
    unsigned char unknown64[4];
    float width, height;
    unsigned char unknown70[4];
    DamageShotDefinition *definition;
    int CollectHit(const IbVec2 *minimum, const IbVec2 *maximum,
        const CoreFloat3 *enemyPosition);
};
struct DamageArea {
    float radius;
    unsigned char unknown04[4];
    float angle;
    unsigned char unknown0C[4];
    float width, height;
    CoreFloat3 position;
    unsigned char unknown24[0x28];
    ZunTimer timer;
    int damage, damageUsed, damageBudget, interval, special;
    unsigned int flags;
};
struct DamagePlayerView {
    unsigned char unknown00[0x10];
    AnmResource *resource;
    unsigned char unknown14[0xF80 - 0x14];
    int statusA, statusB;
    unsigned char unknownF88[0xFA8 - 0xF88];
    DamageShot shots[256];
    unsigned char unknown87A8[0x8EDC - 0x87A8];
    DamageArea areas[2000];
};
typedef char DamageShotSize[(sizeof(DamageShot) == 0x78) ? 1 : -1];
typedef char DamageAreaSize[(sizeof(DamageArea) == 0x78) ? 1 : -1];
typedef char DamageAreaStart[(offsetof(DamagePlayerView, areas) == 0x8EDC) ? 1 : -1];

int DamageShot::CollectHit(const IbVec2 *minimum, const IbVec2 *maximum,
    const CoreFloat3 *enemyPosition) {
    const double halfWidth = (double)width * 0.5;
    const double halfHeight = (double)height * 0.5;
    IbVec2 low((float)((double)position.x - halfWidth),
        (float)((double)position.y - halfHeight));
    IbVec2 high((float)((double)position.x + halfWidth),
        (float)((double)position.y + halfHeight));
    if (definition->type == 2) {
        low.y = (float)((double)low.y - (double)height * 0.5);
        high.y = (float)((double)high.y - (double)height * 0.5);
    }
    if (maximum->y < low.y || maximum->x < low.x ||
        high.y < minimum->y || high.x < minimum->x) return 0;
    if (maximum->y < 0.0f) return 0;
    DamagePlayerView *player = reinterpret_cast<DamagePlayerView *>(g_EnemyFramePlayer);
    if (definition->onHit != NULL && definition->onHit(player, this, enemyPosition) != 0)
        return 0;
    hit = 1;
    int amount = 0;
    if (definition->type == 2) {
        if (animationStopped == 0) {
            g_AnmManager->StopVmById(animation, 2);
            animationStopped = 1;
        }
        if (reinterpret_cast<PrTimer *>(&timer)->IsTickMultiple(4) != 0)
            amount = damage;
    } else if (definition->type == 4) {
        if (reinterpret_cast<PrTimer *>(&timer)->IsTickMultiple(4) != 0)
            amount = damage;
    } else {
        amount = damage;
    }
    if (definition->type != 2 && definition->type != 4) {
        const float oldDepth = AnmHelpers::ResolveVmIdPtr(&animation)->unknown02C;
        AnmHelpers::DeleteVmByIdPtr(&animation);
        if (definition->type == 3 && g_BombInfMini->active != 0) {
            animation = reinterpret_cast<DamagePlayerView *>(g_EnemyFramePlayer)->resource->CreateVmByScript(
                definition->script + 6, NULL, 23, 0);
            amount += damage / 3;
        } else {
            animation = reinterpret_cast<DamagePlayerView *>(g_EnemyFramePlayer)->resource->CreateVmByScript(
                definition->script + 5, NULL, 23, 0);
        }
        AnmVm *vm = AnmHelpers::ResolveVmIdPtr(&animation);
        vm->flags |= 4U;
        vm->unknown02C = oldDepth;
        position.z = 0.1f;
        state = 2;
        velocity.x = (float)((double)velocity.x * 0.125);
        vm->position = position.ToScreen();
    }
    return amount;
}

static __forceinline int ReadDamageIceGauge()
{
    int gauge;
    const unsigned char *const stage = reinterpret_cast<const unsigned char *>(&g_Ow9Game);
    memcpy(&gauge, stage + offsetof(Ow9GameGlobals, iceGauge), sizeof(gauge));
    return gauge;
}

static __forceinline float DamageSquareDistance(double x, double y)
{
    double sum = y * y;
    sum += x * x;
    return (float)sum;
}

// World-space corners occupy three lanes; shot overlap reads only XY.
struct DamageBoundsPoint : IbVec2 {
    float z;
};

int __stdcall CollectEnemyFrameDamage(const CoreFloat3 *current,
    const float *hitbox, int *special) {
    DamagePlayerView *player = reinterpret_cast<DamagePlayerView *>(g_EnemyFramePlayer);
    int total = 0;
    if (player->statusB == player->statusA) return 0;
    const CoreFloat3 *const point = current;
    DamageShot *shot = player->shots;
    DamageBoundsPoint minimum, maximum;
    const double halfWidth = (double)hitbox[0] * 0.5;
    minimum.x = (float)((double)current->x - halfWidth);
    const double halfHeight = (double)hitbox[1] * 0.5;
    minimum.y = (float)((double)current->y - halfHeight);
    maximum.x = (float)((double)current->x + halfWidth);
    maximum.y = (float)((double)current->y + halfHeight);
    if (special != NULL) *special = 0;
    int remaining = 256;
    do {
        if (shot->state != 0 && shot->state != 2)
            total += shot->CollectHit(&minimum, &maximum, point);
        ++shot;
    } while (--remaining != 0);
    if (total > 0) {
        CbmAddPower(2);
        const int old = g_Ow9Game.iceGauge;
        g_Ow9Game.iceGauge += g_EnemyMgrMini->field6B218 != 0 ? 10 : 100;
        if (g_Ow9Game.iceGauge > 10000) g_Ow9Game.iceGauge = 10000;
        if (old < 10000 && g_Ow9Game.iceGauge >= 10000) g_SoundManager.PlaySfx(0x4A);
        if (old < 3000 && ReadDamageIceGauge() >= 3000) g_SoundManager.PlaySfx(0x49);
    }
    if (total >= 160) total = 160;
    DamageArea *area = player->areas;
    int index = 0;
    do {
        const ZunTimer &timer = area->timer;
        if ((area->flags & 1U) && (timer.current == timer.previous ||
            timer.current % area->interval != 0)) {
            bool overlaps;
            if (!(area->flags & 2U)) {
                if (area->angle == 0.0f) {
                    overlaps = !((double)area->position.x - (double)area->width * 0.5 > maximum.x ||
                        (double)area->position.x + (double)area->width * 0.5 < minimum.x ||
                        (double)area->position.y - (double)area->height * 0.5 > maximum.y ||
                        (double)area->position.y + (double)area->height * 0.5 < minimum.y);
                } else {
                    CoreFloat3 delta;
                    delta.x = current->x - area->position.x;
                    delta.y = current->y - area->position.y;
                    const float negativeAngle = -area->angle;
                    const float sine = sinf(negativeAngle);
                    const float cosine = cosf(negativeAngle);
                    CoreFloat3 turned;
                    turned.y = cosine * delta.y + sine * delta.x;
                    turned.x = cosine * delta.x - sine * delta.y;
                    const float negativeWidth = -area->width;
                    const float negativeHeight = -area->height;
                    overlaps = !((double)negativeWidth * 0.5 > (double)turned.x + (double)hitbox[0] * 0.5 ||
                        (double)area->width * 0.5 < (double)turned.x - (double)hitbox[0] * 0.5 ||
                        (double)negativeHeight * 0.5 > (double)turned.y + (double)hitbox[1] * 0.5);
                    if (overlaps && (double)area->height * 0.5 < (double)turned.y - (double)hitbox[1] * 0.5)
                        goto NextDamageArea;
                }
            } else {
                const double r = area->radius;
                const double dy = (double)area->position.y - current->y;
                const double dx = (double)area->position.x - current->x;
                const float distanceSquared = DamageSquareDistance(dx, dy);
                overlaps = !(r * r < (double)distanceSquared);
            }
            if (overlaps) {
                if (special != NULL) *special |= area->special != 0 ? 2 : 0;
                total += area->damage;
                area->damageUsed += area->damage;
                if (area->damageBudget <= area->damageUsed) area->damage = 0;
            }
        }
    NextDamageArea:
        ++area;
    } while (++index != 2000);
    if (total >= 2000) total = 2000;
    if (total != 0) {
        g_Score += (total / 10 + 10) / 10;
        if (g_Score >= 1000000000) g_Score = 999999999;
    }
    return total;
}
}
