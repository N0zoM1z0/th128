#pragma once
#include "LowFpuWaveA.hpp"
#include "EclVmHelpers.hpp"
#include "ZunTimer.hpp"

namespace th128 {
struct RestartTimerVm : LfaEclVm {
    unsigned char unknown11BC[0x1434 - 0x11BC];
    ZunTimer restartTimer;
};
struct EnemyVmBank {
    unsigned char unknown00[0x5C];
    RestartTimerVm *vms[8];
    void RestartBossDead();
    void RestartBossEscape();
};
}
