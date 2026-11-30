#pragma once

#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "MenuCursor.hpp"
#include <stddef.h>

namespace th128 {

struct GuiDialogPosition : ZunVec3 {
    GuiDialogPosition() {}
    GuiDialogPosition(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

struct GuiDialogObject {
    int index;
    ZunTimer timer004;
    ZunTimer timer018;
    ZunTimer timer02C;
    AnmId vmIds[10];
    AnmId effectVm;
    AnmId nameVm;
    unsigned int unknown070;
    unsigned int unknown074;
    MenuCursor cursor;
    int field150;
    const unsigned char *script;
    GuiDialogPosition position158;
    GuiDialogPosition position164;
    GuiDialogPosition position170;
    int field17C;
    unsigned int flags;
    int field184;
    int field188;
    int field18C;
    int field190;
    int field194;
    int field198;
    float field19C;
    GuiDialogPosition position1A0;
    unsigned int unknown1AC;

    GuiDialogObject(const unsigned char *script);
};

typedef char GuiDialogObjectSize[(sizeof(GuiDialogObject) == 0x1B0) ? 1 : -1];
typedef char GuiDialogObjectCursorOffset[(offsetof(GuiDialogObject, cursor) == 0x78) ? 1 : -1];
typedef char GuiDialogObjectScriptOffset[(offsetof(GuiDialogObject, script) == 0x154) ? 1 : -1];
typedef char GuiDialogObjectFlagsOffset[(offsetof(GuiDialogObject, flags) == 0x180) ? 1 : -1];

extern AnmResource *g_GuiDialogResource;
extern int g_GuiDialogProgress;
extern int g_GuiDialogProgressCounter;
void ClearDialogueBullets();
void ClearDialogueEnemies();
void __stdcall StartGuiDialog(int index);

} // namespace th128
