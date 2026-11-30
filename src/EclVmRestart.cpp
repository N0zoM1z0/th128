#include "EclVmRestart.hpp"

namespace th128 {
inline void ResetRestartTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}

void EnemyVmBank::RestartBossDead() {
    for (int i = 0; i < 8; ++i) {
        if (vms[i] != 0) {
            ResetRestartTimer(vms[i]->restartTimer);
            EclContextNode *node = (EclContextNode *)vms[i]->f11b4;
            while (node != 0) {
                EclContextNode *next = node->next;
                delete node->ctx;
                delete node;
                node = next;
            }
            vms[i]->Reset();
            RestartTimerVm *vm = vms[i];
            vm->curFrame->sub = ((SptResourceInf *)vm->resource)->FindSub("BossDead");
            vm->curFrame->time = 0.0f;
        }
    }
}

void EnemyVmBank::RestartBossEscape() {
    for (int i = 0; i < 8; ++i) {
        if (vms[i] != 0) {
            ResetRestartTimer(vms[i]->restartTimer);
            EclContextNode *node = (EclContextNode *)vms[i]->f11b4;
            while (node != 0) {
                EclContextNode *next = node->next;
                delete node->ctx;
                delete node;
                node = next;
            }
            vms[i]->Reset();
            RestartTimerVm *vm = vms[i];
            vm->curFrame->sub = ((SptResourceInf *)vm->resource)->FindSub("BossEscape");
            vm->curFrame->time = 0.0f;
        }
    }
}
}
