#include "FreezePulseStart.hpp"
#include "SoundManager.hpp"
#include "OpusWave09.hpp"
#include <string.h>
namespace th128 {
void FreezePulse::Start(const CoreFloat3 *position)
{
    this->active = 1;
    this->timer.Initialize();
    this->timer.current = 0;
    this->timer.previous = -1;
    this->timer.currentF = 0.0f;
    memset(&this->motion, 0, sizeof(this->motion));
    this->motion.pos = *position;
    this->vmId = g_FreezePulseStartManager->worldResource->Create(23, 33, position);
    g_FreezePulseStartManager->pulseActive = 1;
    g_SoundManager.PlaySfxWithPan(47, position->x);
    FreezePulseStartManager *manager = g_FreezePulseStartManager;
    this->trackedArea = reinterpret_cast<FreezeTrackedAreaManager *>(manager)->Create(
        reinterpret_cast<const ZunVec3 *>(&this->motion.pos), 50.0f,
        manager->storedGauge / 100, 1);
}
void StartAvailableFreezePulse(const CoreFloat3 *position)
{
    g_FreezePulseStartManager->storedGauge = g_Ow9Game.iceGauge;
    FreezePulse *pulse = g_FreezePulseStartManager->pulses;
    for (int i = 0; i < 2; ++i, ++pulse) {
        if (pulse->active == 0) {
            pulse->active = 1;
            pulse->timer.Initialize();
            pulse->timer.current = 0;
            pulse->timer.previous = -1;
            pulse->timer.currentF = 0.0f;
            memset(&pulse->motion, 0, sizeof(pulse->motion));
            pulse->motion.pos = *position;
            pulse->vmId = g_FreezePulseStartManager->worldResource->Create(23, 33, position);
            g_FreezePulseStartManager->pulseActive = 1;
            g_SoundManager.PlaySfxWithPan(47, position->x);
            FreezePulseStartManager *manager = g_FreezePulseStartManager;
            pulse->trackedArea = reinterpret_cast<FreezeTrackedAreaManager *>(manager)->Create(
                reinterpret_cast<const ZunVec3 *>(&pulse->motion.pos), 50.0f,
                manager->storedGauge / 100, 1);
            g_Ow9Game.iceGauge = 0;
            return;
        }
    }
    g_Ow9Game.iceGauge = 0;
}
}
