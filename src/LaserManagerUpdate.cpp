#include "ItemLaserHelpers.hpp"
#include "GameThreadHelpers.hpp"
#include "ZunTimer.hpp"
#include "EnemyDeath.hpp"
#include "Supervisor.hpp"
#include <d3d9.h>

namespace {
// List view of LaserDataInf: only the per-frame slots and bookkeeping.
struct ManagedLaser {
    virtual void Slot00(float distance, float *point) = 0;
    virtual void Slot01() = 0;
    virtual void Slot02(int argument) = 0;
    virtual int Slot03(const void *packet) = 0;
    virtual int Update() = 0;
    virtual int Draw() = 0;
    virtual int Release() = 0;

    ManagedLaser *prev, *next;
    int state, kind;
    ZunTimer age;
    unsigned char unknown28[0x7C - 0x28];
    unsigned char cancelTicks, updated;
};
static_assert(offsetof(ManagedLaser, age) == 0x14 &&
    offsetof(ManagedLaser, cancelTicks) == 0x7C, "managed laser view");

struct LaserManagerView {
    unsigned char unknown000[0x18];
    ManagedLaser *head;
    unsigned char unknown01C[0x5D0 - 0x1C];
    ManagedLaser *tail;
    int count;

    __forceinline void Remove(ManagedLaser *laser) {
        laser->Release();
        --count;
        laser->prev->next = laser->next;
        if (laser->next != NULL)
            laser->next->prev = laser->prev;
        if (tail == laser)
            tail = laser->prev;
        ::operator delete(laser);
    }
};
static_assert(offsetof(LaserManagerView, count) == 0x5D4, "laser manager view");

__forceinline void TickLaserAge(ZunTimer &age) {
    int current = age.current;
    const float *speed = age.gameSpeed;
    age.previous = current;
    if (*speed > static_cast<double>(0.99f) && *speed < 1.01f) {
        float next = age.currentF + 1.0f;
        age.current = current + 1;
        age.currentF = next;
    } else {
        // The reference keeps the rate as the x87 load, as in the target.
        const float &rate = *age.gameSpeed;
        const float next = rate + age.currentF;
        age.currentF = next;
        age.current = static_cast<int>(next);
    }
}

// The player's contact countdown, with the resource and position of its effect.
struct LaserContactPlayer {
    unsigned char unknown00000[0x10];
    th128::EnemyWorldAnimationResource *animations;
    unsigned char unknown00014[0xECC - 0x14];
    CoreFloat3 position;
    unsigned char unknown00ED8[0x438EC - 0xED8];
    unsigned int flags;
    unsigned char unknown438F0[0x43A90 - 0x438F0];
    int contactTicks;
};
static_assert(offsetof(LaserContactPlayer, contactTicks) == 0x43A90, "contact player view");
}
extern LaserContactPlayer *g_LaserContactPlayer; // 0x004B8A80

// 0x0042A150
__declspec(noinline) int IlLaserMgrCalc(LaserManagerView *manager) {
    LaserContactPlayer *player = g_LaserContactPlayer;
    ManagedLaser *laser = manager->head;
    const int contact = player->contactTicks;
    if (contact != 0) {
        player->contactTicks = contact - 1;
        if (player->contactTicks <= 0) {
            player->flags &= ~8u;
            player->contactTicks = 0;
        }
    }
    ManagedLaser *next;
    for (; laser != NULL; laser = next) {
        next = laser->next;
        if (laser->cancelTicks != 0) {
            ++laser->cancelTicks;
            if (laser->cancelTicks >= 2) {
                manager->Remove(laser);
                continue;
            }
        }
        if (laser->state == 1) {
            manager->Remove(laser);
            continue;
        }
        if (laser->Update() != 0) {
            manager->Remove(laser);
            continue;
        }
        TickLaserAge(laser->age);
        laser->updated = 1;
    }
    if (contact == 0 && g_LaserContactPlayer->contactTicks != 0)
        g_LaserContactPlayer->animations->Create(0x17, 0x11, &g_LaserContactPlayer->position);
    return 1;
}

// 0x0042A370: the frame-skip flag freezes game time around the update.
int __fastcall CbeCb42a370(void *manager) {
    GtGameThread *game = g_GtGameThread;
    if (((game->flags60 >> 2) | game->flags60) & 1)
        return 1;
    if (game->flags60 & 0x400)
        return 1;
    if (game->flags60 & 2) {
        const float speed = g_TimeScale;
        g_TimeScale = 0.0f;
        const int result = IlLaserMgrCalc(static_cast<LaserManagerView *>(manager));
        g_TimeScale = speed;
        return result;
    }
    return IlLaserMgrCalc(static_cast<LaserManagerView *>(manager));
}

// 0x0042A2E0: clear the playfield depth buffer, then draw every live laser.
int IlLaserMgr::Draw() {
    D3DRECT playfield = {128, 16, 512, 464};
    g_Supervisor.d3dDevice->Clear(1, &playfield, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
    ManagedLaser *laser = reinterpret_cast<LaserManagerView *>(this)->head;
    while (laser != NULL) {
        ManagedLaser *next = laser->next;
        if (laser->state != 1)
            laser->Draw();
        laser = next;
    }
    return 1;
}
