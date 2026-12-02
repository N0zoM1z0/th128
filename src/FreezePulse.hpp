#pragma once
#include "CoreMathHelpers.hpp"
#include "ZunTimer.hpp"
#include "AnmManager.hpp"
namespace th128 {
struct FreezeTrackedArea;
struct FreezePulse {
    int active;
    CoreMotionState motion;
    FreezeTrackedArea *trackedArea;
    ZunTimer timer;
    AnmId vmId;
    int Update();
    void Start(const CoreFloat3 *position);
};
typedef char FreezePulseSize[(sizeof(FreezePulse) == 0x54) ? 1 : -1];
typedef char FreezePulseTimerOffset[(offsetof(FreezePulse, timer) == 0x3C) ? 1 : -1];
typedef char FreezePulseVmOffset[(offsetof(FreezePulse, vmId) == 0x50) ? 1 : -1];
}
