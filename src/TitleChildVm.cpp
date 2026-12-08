#include "TitleChildVm.hpp"

namespace th128 {
// 0x00444E80: jump a title VM's child (or the VM itself for -1) to a frame.
void TitleMenuChildVms::SetChildFrame(int slot, int scriptId, short frame)
{
    AnmVm *vm = Ow6ResolveVm(&anmIds[slot]);
    AnmVm *child = Ow6FindChild(vm, scriptId);
    if (child->stopCallback != 0)
        child->stopCallback(child, frame);
    child->currentFrame = frame;
    child->Update();
}

// 0x00444F00: set a sprite of the title resource (+0x14) on a child of the
// title VM in slot 0xD2.
void TitleMenuChildVms::SetChildSprite(int scriptId, int spriteId)
{
    AnmVm *vm = Ow6ResolveVm(&anmIds[0xD2]);
    AnmVm *child = Ow6FindChild(vm, scriptId);
    Zc8AnmSetSprite(reinterpret_cast<Zc8AnmVm *>(child), Resource(), spriteId);
}
}
