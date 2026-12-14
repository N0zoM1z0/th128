#include "PlayerUpdate.hpp"
#include "BombState.hpp"
#include "CardInf.hpp"
#include "CleanBatchD.hpp"
#include "CleanBatchM.hpp"

namespace th128 {
namespace {
// Both option IDs expand the lookup and child interrupt in the original loop.
__forceinline AnmVm *FindOptionAnimation(AnmId id)
{
    if (id.id == 0) return 0;
    AnmManager *manager = g_AnmManager;
    for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next) {
        if (node->vm->id == id.id) return node->vm;
    }
    for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next) {
        if (node->vm->id == id.id) return node->vm;
    }
    return 0;
}

__forceinline void StopOptionAnimation(AnmId id)
{
    AnmVm *vm = FindOptionAnimation(id);
    if (vm == 0) return;
    if (vm->stopCallback != 0) vm->stopCallback(vm, 1);
    vm->currentFrame = 1;
    if (vm->childNode.previous == 0) {
        for (AnmVmListNode *node = vm->childNode.next; node != 0; node = node->next) {
            AnmVm *child = node->vm;
            if (child->stopCallback != 0) child->stopCallback(child, 1);
            child->currentFrame = 1;
        }
    }
}
inline void ResetDeathTimer(ZunTimer &timer, int value)
{
    timer.Initialize();
    timer.currentF = (float)value;
    timer.current = value;
    timer.previous = value - 1;
}
} // namespace

void PlayerUpdateState::HandleDeath()
{
    CbmAddPower(-10000);
    AdjustPlayerBombGauge(2500);
    g_PlayerUpdateGame.fAC = 10000;
    if (g_PlayerUpdateGame.f3C >= 0) {
        CbdUpdateMeterA(reinterpret_cast<CbdMeterOwner *>(g_PlayerUpdateGui),
            g_PlayerUpdateGame.f3C, g_PlayerUpdateGame.f40);
    }

    state = 2;
    ResetDeathTimer(stateTimer, 0);
    ResetDeathTimer(protection, 180);
    resource->BindVmScript(&vms[0], 0);

    // Visit the two animation IDs at the same offset in each option record.
    unsigned char *const optionsBase = reinterpret_cast<unsigned char *>(&options) +
        offsetof(PlayerOption, primaryVm);
    for (int i = 0; i < 8; ++i) {
        unsigned char *ids = optionsBase + i * sizeof(PlayerOption);
        const AnmId primary = *reinterpret_cast<AnmId *>(ids);
        PlayerOption &option = *reinterpret_cast<PlayerOption *>(ids - offsetof(PlayerOption, primaryVm));
        option.state = 0;
        StopOptionAnimation(primary);
        StopOptionAnimation(*reinterpret_cast<AnmId *>(ids +
            offsetof(PlayerOption, indicatorVm) - offsetof(PlayerOption, primaryVm)));
    }
    previousOptionCount = 0;

    CardInf *card = g_CardInf;
    if (card->flags & 1u) {
        if (card->timer.current >= 60) {
            card->bonus = 0;
            card->flags &= ~0x46u;
        } else if (g_BombState->active != 0) {
            card->flags |= 0x40u;
        }
    }

    g_PlayerUpdateGame.f70 -= 1024;
    if (g_PlayerUpdateGame.f70 > 1024)
        g_PlayerUpdateGame.f70 = 1024;
    else if (g_PlayerUpdateGame.f70 < -1024)
        g_PlayerUpdateGame.f70 = -1024;
}
} // namespace th128
