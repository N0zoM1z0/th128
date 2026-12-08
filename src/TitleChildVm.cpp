#include "OpusWave06.hpp"

namespace th128 {
// Further title menu child-VM helpers beside SetChildVisible/ClearChildVisible.
struct TitleMenuChildVms : Ow6TitleMenu
{
    void SetChildFrame(int slot, int scriptId, short frame);
};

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
}
