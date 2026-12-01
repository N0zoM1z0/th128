#pragma once
#include "EndingInitialization.hpp"
namespace th128 {
struct EndingInstruction {
    unsigned short frame;
    unsigned char opcode, payloadSize;
};
// Extended physical view of the same 0xF0 state; original type identity unproved.
struct EndingScriptView {
    int unknown00;
    ZunTimer timer, instructionTimer, waitTimer;
    AnmId textVms[5];
    const EndingInstruction *instruction;
    unsigned char unknown58[0x70 - 0x58];
    const char *imageName;
    unsigned int flags;
    int line;
    unsigned int color;
    AnmResource *resources[4];
    AnmId imageVms[16];
    ThreadInf thread;
    int imageSlot;
};
extern unsigned int g_EndingPressedInput;
unsigned int LoadEndingImage(EndingScriptState *state);
unsigned int EndingImageLoadThread();
unsigned int LoadEndingImageFromGlobal();
typedef char EndingInstructionSize[(sizeof(EndingInstruction) == 4) ? 1 : -1];
typedef char EndingScriptViewSize[(sizeof(EndingScriptView) == 0xF0) ? 1 : -1];
typedef char EndingScriptResourcesOffset[(offsetof(EndingScriptView, resources) == 0x80) ? 1 : -1];
typedef char EndingScriptImagesOffset[(offsetof(EndingScriptView, imageVms) == 0x90) ? 1 : -1];
}
