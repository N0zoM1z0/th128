#pragma once
#include "FreezePulse.hpp"
#include "FreezeTrackedArea.hpp"
#include "EnemyDeath.hpp"
namespace th128 {
// Overlapping partial view of the same original manager slot as the area pool.
struct FreezePulseStartManager {
    unsigned char unknown000[0x10];
    FreezePulse pulses[3];
    unsigned char unknown10C[0x65DDC - 0x10C];
    EnemyWorldAnimationResource *worldResource;
    unsigned char unknown65DE0[0x6B200 - 0x65DE0];
    int storedGauge;
    unsigned char unknown6B204[0x6B218 - 0x6B204];
    int pulseActive;
};
typedef char FreezePulseSlotsOffset[(offsetof(FreezePulseStartManager, pulses) == 0x10) ? 1 : -1];
typedef char FreezePulseResourceOffset[(offsetof(FreezePulseStartManager, worldResource) == 0x65DDC) ? 1 : -1];
typedef char FreezePulseGaugeOffset[(offsetof(FreezePulseStartManager, storedGauge) == 0x6B200) ? 1 : -1];
typedef char FreezePulseActiveOffset[(offsetof(FreezePulseStartManager, pulseActive) == 0x6B218) ? 1 : -1];
extern FreezePulseStartManager *g_FreezePulseStartManager;
void StartAvailableFreezePulse(const CoreFloat3 *position);
}
