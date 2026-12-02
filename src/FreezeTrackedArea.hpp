#pragma once
#include "BombGridReset.hpp"
#include "AnmManager.hpp"
namespace th128 {
// Partial TH128-local views; original class and TU identities remain provisional.
struct FreezeTrackedArea : BombTrackedObject {
    AnmId primaryVm, secondaryVm;
    unsigned int counter;
    BombTrackedNode allNode;
    void Initialize(const ZunVec3 *point, float radius, int frames);
    void Clear();
    void InsertIntoLists();
};
struct FreezeTrackedAreaManager {
    unsigned char unknown000[0x10C];
    FreezeTrackedArea areas[4000];
    int cursor;
    BombTrackedNode allAreas;
    BombTrackedNode cells[80];
    FreezeTrackedArea *Create(const ZunVec3 *point, float radius, int frames, int kind);
};
extern FreezeTrackedAreaManager *g_FreezeTrackedAreaManager;
typedef char TrackedBaseSize[(sizeof(BombTrackedObject) == 0x50) ? 1 : -1];
typedef char TrackedAreaSize[(sizeof(FreezeTrackedArea) == 0x68) ? 1 : -1];
typedef char TrackedAreaTimer[(offsetof(FreezeTrackedArea, timer) == 0x20) ? 1 : -1];
typedef char TrackedAreaPhase[(offsetof(FreezeTrackedArea, phaseTimer) == 0x34) ? 1 : -1];
typedef char TrackedAreaAllNode[(offsetof(FreezeTrackedArea, allNode) == 0x5C) ? 1 : -1];
typedef char TrackedAreaCursor[(offsetof(FreezeTrackedAreaManager, cursor) == 0x65A0C) ? 1 : -1];
typedef char TrackedAreaCells[(offsetof(FreezeTrackedAreaManager, cells) == 0x65A1C) ? 1 : -1];
}
