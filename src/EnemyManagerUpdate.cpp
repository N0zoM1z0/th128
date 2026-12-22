#include "EnemyActor.hpp"
#include "GameThreadHelpers.hpp"
#include "CleanBatchM.hpp"
#include "ReplayInitBatch.hpp"

namespace {
struct EnemyManagerUpdateView {
    unsigned char unknown00[0x24];
    int damageFromSpecial;
    int damageFromNormal;
    unsigned char unknown2C[0xA0 - 0x2C];
    ZunTimer age;
    EmSub1098B *scriptRegistry;
    EmListNode *head;
};
static_assert(offsetof(EnemyManagerUpdateView, age) == 0xA0 &&
    offsetof(EnemyManagerUpdateView, head) == 0xB8, "enemy manager update view");
}

__declspec(noinline) int EmEnemyMgrUpdate(EmEnemyMgr *manager) {
    EnemyManagerUpdateView *mgr = reinterpret_cast<EnemyManagerUpdateView *>(manager);
    EmListNode *node = mgr->head;
    mgr->damageFromSpecial = 0;
    mgr->damageFromNormal = 0;
    while (node != NULL) {
        th128::EnemyActor *actor = static_cast<th128::EnemyActor *>(node->owner);
        EmListNode *next = node->next;
        if ((actor->data.flags & 0x04000000u) == 0 &&
            reinterpret_cast<th128::EnemyFrameData &>(actor->data).Update() == 0) {
            static_cast<th128::EnemyActor *>(node->owner)->data.flags &= ~0x00080000u;
        } else {
            delete static_cast<th128::EnemyActor *>(node->owner);
        }
        node = next;
    }
    int special = mgr->damageFromSpecial;
    if (special > 0) {
        if (special >= 1700)
            special = 1700;
        th128::CbmAddPower(special / 2);
    }
    if (mgr->damageFromNormal > 0) {
        th128::CbmAddPower(1);
        if (g_RibGameState.rank == 0)
            th128::CbmAddPower(1);
    }
    ZunTimer &age = mgr->age;
    int current = age.current;
    const float *speed = age.gameSpeed;
    age.previous = current;
    if (*speed > static_cast<double>(0.99f) && *speed < 1.01f) {
        age.current = ++current;
        age.currentF = static_cast<float>(1.0 + age.currentF);
    } else {
        const float value = *speed + age.currentF;
        age.currentF = value;
        age.current = static_cast<int>(value);
    }
    return 1;
}

// The gates read the live flag word each time instead of a named copy.
int __fastcall EmEnemyMgrOnCalc(void *manager) {
    GtGameThread *game = g_GtGameThread;
    if (game == NULL)
        return 1;
    if (((game->flags60 >> 2) | game->flags60) & 1)
        return 1;
    if (game->flags60 & 0x400)
        return 1;
    if (game->flags60 & 2)
        return 1;
    return EmEnemyMgrUpdate(static_cast<EmEnemyMgr *>(manager));
}
