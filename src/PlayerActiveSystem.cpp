#include "PlayerFrameHandlers.hpp"
#include "PlayerUpdate.hpp"
#include "PlayerStageReset.hpp"
#include "AsciiInf.hpp"
#include "BombState.hpp"
#include "DirectSoundStream.hpp"
#include "FreezePulseStart.hpp"
#include "OpusWave09.hpp"
#include "UpdateTimer.hpp"

#include <string.h>

extern unsigned int g_GdInput21C;

namespace th128 {

// 0x0043F160: dispatches shot records for the current fire tick and power rank.
int FirePlayerChargeShots(PlayerUpdateState *player, int tick);

namespace {
static_assert(offsetof(SoundManager, channels) + 70 * sizeof(SfxChannel) == 0x2018,
    "charge loop buffer at 0x004D7A80");

inline bool RepeatingShot() {
    const unsigned int buttons = g_PlayerUpdateButtons;
    return (buttons & 0x200u) != 0 && (buttons & 1u) == 0;
}

inline const ZunVec3 &CurrentPlayerPosition() {
    return reinterpret_cast<PlayerUpdateState *>(g_PlayerStageReset)->position;
}

inline int ReadActiveIceGauge() {
    const unsigned char *const game = reinterpret_cast<const unsigned char *>(&g_Ow9Game);
    int value;
    memcpy(&value, game + offsetof(Ow9GameGlobals, iceGauge), sizeof(value));
    return value;
}

inline void PublishIndicatorScale(unsigned int &stateFlags, unsigned int &flags, CoreFloat2 &scale, float factor) {
    stateFlags &= ~4u;
    scale.x = factor;
    flags |= 8u;
    scale.y = factor;
}

inline void InitializeFireTimer(ZunTimer &timer, int tick) {
    timer.Initialize();
    timer.currentF = (float)tick;
    timer.current = tick;
    timer.previous = tick - 1;
}

inline AnmVm *ResolveChargeIndicator(AnmId &slot) {
    const AnmId id = slot;
    AnmVm *const vm = g_AnmManager->GetVmById(id);
    if (vm == 0)
        slot.id = 0;
    return vm;
}
}

int __stdcall UpdatePlayerActiveSystem(PlayerUpdateState *player) {
    if (player->state == 1) {
        if (player->chargeTimer.current < 0) {
            if ((g_GdInput21C & 1u) == 0 && !RepeatingShot())
                goto UpdateCharge;
            InitializeFireTimer(player->chargeTimer, 0);
        }
        {
            ZunTimer &fire = player->chargeTimer;
            if (fire.current != fire.previous)
                FirePlayerChargeShots(player, player->chargeTimer.current);
            if (player->chargeTimer.current >= 6 && (g_GdInput21C & 1u) != 0)
                SetUpdateTimerCurrent(&fire, -1);
            if (player->chargeTimer.current >= 14) {
                InitializeFireTimer(fire, -1);
                if (RepeatingShot())
                    SetUpdateTimerCurrent(&fire, 0);
            } else {
                fire.Increment();
            }
        }

    UpdateCharge:
        ZunTimer &charge = player->cooldown;
        int &lastIceGauge = reinterpret_cast<int &>(player->unknown438F0[1]);
        const int chargeTick = charge.current;
        if (chargeTick >= 0) {
            player->speed = 1.0f;
            BombState *bomb = g_BombState;
            if ((g_PlayerUpdateButtons & 1u) != 0 && !g_EnemyMgrMini->field6B218 && !bomb->active) {
                charge.Increment();
                if (charge.current == 15)
                    g_SoundManager.PlaySfx(31);
                if (charge.current == 45)
                    g_SoundManager.PlaySfx(70);
                if (charge.current >= 20) {
                    int gain;
                    if (charge.current <= 45)
                        gain = 5;
                    else if (charge.current <= 80)
                        gain = 10;
                    else if (charge.current <= 110)
                        gain = 12;
                    else
                        gain = 13 + 2 * (charge.current > 140);
                    Ow9AddIceGauge(gain);
                }
                if (charge.current >= 45) {
                    if (lastIceGauge < 3000 && g_Ow9Game.iceGauge >= 3000) {
                        g_SoundManager.StopSfx(31);
                        g_SoundManager.PlaySfx(32);
                    }
                    lastIceGauge = g_Ow9Game.iceGauge;
                }
                IDirectSoundBufferStreamView *buffer =
                    reinterpret_cast<IDirectSoundBufferStreamView *>(g_SoundManager.channels[70].buffer);
                buffer->SetPan((LONG)(CurrentPlayerPosition().x * 1000.0 / 192.0));
            } else {
                if (chargeTick > 0) {
                    if (chargeTick >= 45 && g_Ow9Game.iceGauge >= 3000 && !bomb->active) {
                        SetUpdateTimerCurrent(&charge, -40);
                        StartAvailableFreezePulse(reinterpret_cast<const CoreFloat3 *>(&player->position));
                    } else {
                        SetUpdateTimerCurrent(&charge, 0);
                    }
                    g_SoundManager.StopSfx(31);
                    g_SoundManager.StopSfx(70);
                }
                Ow9AddIceGauge(5);
            }
        } else {
            charge.Increment();
        }
    } else {
        player->volumeGate = 0;
        player->volumeByte = 0;
    }

    const ZunVec3 &world = CurrentPlayerPosition();
    ZunVec3 label = {(float)(world.x + 128.0 + 192.0), (float)(world.y + 16.0), world.z};
    AsciiInf *text = g_AsciiInf;
    text->alignmentX = 7;
    text->unknown1C878 = 0;
    text->unknown1C87C = 2;
    label.y = (float)(label.y - 24.0);
    text->scaleY = text->scaleX = 1.0f;
    unsigned int labelColor;
    if (g_Ow9Game.iceGauge < 3000)
        labelColor = 0x80808080u;
    else
        labelColor = g_Ow9Game.iceGauge < 10000 ? 0xA080D0E0u : 0xA080F0F0u;
    text->color.value = labelColor;
    if (ReadActiveIceGauge() >= 3000) {
        text->scaleY = text->scaleX = 1.5f;
        if (ReadActiveIceGauge() >= 3000 && player->cooldown.current >= 45)
            text->scaleY = text->scaleX = 2.0f;
    }
    text->CreateTextF(&label, "%d%%", ReadActiveIceGauge() / 100);
    text = g_AsciiInf;
    text->scaleY = text->scaleX = 1.0f;
    text->alignmentX = 0;
    text->unknown1C87C = text->unknown1C878 = 1;
    text->color.value = 0xFFFFFFFFu;

    if (player->cooldown.current > 0) {
        if (player->indicatorId.id == 0) {
            AnmResource *resource = static_cast<AnmResource *>(g_EnemyMgrMini->field65DDC);
            const AnmId id = resource->CreateVmByScript(30, 0, 23, 0);
            player->indicatorId.id = id.id;
        }
    } else {
        AnmId &slot = player->indicatorId;
        if (ResolveChargeIndicator(slot)) {
            g_AnmManager->StopVmById(slot, 1);
            slot.id = 0;
        }
        player->unknown438F0[1] = 0;
    }
    AnmId indicatorId;
    memcpy(&indicatorId, &player->indicatorId, sizeof(indicatorId));
    if (indicatorId.id != 0) {
        AnmManager *manager = g_AnmManager;
        const ZunVec3 &position = CurrentPlayerPosition();
        AnmVm *indicator = manager->GetVmById(indicatorId);
        if (indicator != 0) {
            indicator->position.x = (float)(position.x + 128.0 + 192.0);
            indicator->position.y = (float)(position.y + 16.0);
            indicator->position.z = position.z;
        }
    }

    AnmVm &vm = player->vms[1];
    CoreFloat2 &scale = reinterpret_cast<CoreFloat2 &>(vm.scaleX);
    const int gauge = g_Ow9Game.iceGauge;
    if (gauge < 3000) {
        vm.flags = (vm.flags & ~0xC0u) | 0x20u;
        PublishIndicatorScale(vm.stateFlags, vm.flags, scale, 1.1f);
        vm.color = 0x00FFFFFFu;
        return 0;
    }
    if (gauge < 10000) {
        vm.flags = (vm.flags & ~0xC0u) | 0x20u;
        vm.color = 0x50FFFF80u;
        PublishIndicatorScale(vm.stateFlags, vm.flags, scale, 1.3f);
    } else {
        vm.flags = (vm.flags & ~0xC0u) | 0x20u;
        vm.color = 0xC0FFFF00u;
        PublishIndicatorScale(vm.stateFlags, vm.flags, scale, 1.3f);
    }
    return 0;
}

} // namespace th128
