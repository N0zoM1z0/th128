#include "ActorControl.hpp"
namespace th128 {
namespace {
inline void DisableEnemyChains(EnemyClearManager *enemy)
{
    if (enemy->calcElement != 0) enemy->calcElement->flags &= ~2u;
    if (enemy->drawElement != 0) enemy->drawElement->flags &= ~2u;
}
inline void MarkResourceVms(AnmManager *anm, AnmResource *resource)
{
    for (AnmVmListNode *node = anm->worldVms; node != 0;) {
        AnmVmListNode *next = node->next;
        AnmVm *vm = node->vm;
        if (vm->resource == resource) vm->flags |= 0x20000000u;
        node = next;
    }
    for (AnmVmListNode *node = anm->uiVms; node != 0;) {
        AnmVmListNode *next = node->next;
        AnmVm *vm = node->vm;
        if (vm->resource == resource) vm->flags |= 0x20000000u;
        node = next;
    }
}
}
void __stdcall ClearEnemyControl(EnemyClearManager *enemy)
{
    AnmManager *anm = g_AnmManager;
    for (int group = 0; group < 8; ++group)
        MarkResourceVms(anm, anm->loadedAnms[group + 8]);
    for (EnemyClearNode *node = enemy->head; node != 0;) {
        EnemyClearNode *next = node->next;
        if (node->entry != 0) delete node->entry;
        node = next;
    }
    enemy->nextId = 0;
    enemy->field5C = 0;
    DisableEnemyChains(enemy);
}
void EnablePlayerAndRebuildOptions()
{
    PlayerStageResetState *player = g_PlayerStageReset;
    player->calcElement->flags |= 2u;
    player->drawElement->flags |= 2u;
    player->RebuildOptions();
}
}
