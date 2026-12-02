#pragma once
#include "AnmManager.hpp"
#include "Chain.hpp"
#include "PlayerStageReset.hpp"
namespace th128 {
// Partial virtual/layout views; original class identities remain provisional.
struct EnemyClearEntry {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual ~EnemyClearEntry();
};
struct EnemyClearNode {
    EnemyClearEntry *entry;
    EnemyClearNode *next;
};
struct EnemyClearManager {
    unsigned char unknown000[8];
    ChainElem *calcElement, *drawElement;
    unsigned char unknown010[0x5C - 0x10];
    int field5C;
    unsigned char unknown060[0xB8 - 0x60];
    EnemyClearNode *head;
    unsigned char unknown0BC[8];
    int nextId;
};
typedef char EnemyClearHeadOffset[(offsetof(EnemyClearManager, head) == 0xB8) ? 1 : -1];
typedef char EnemyClearIdOffset[(offsetof(EnemyClearManager, nextId) == 0xC4) ? 1 : -1];
void __stdcall ClearEnemyControl(EnemyClearManager *enemy);
void EnablePlayerAndRebuildOptions();
}
