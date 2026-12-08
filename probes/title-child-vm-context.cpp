#include "../src/TitleChildVm.hpp"
using namespace th128;
extern "C" int __stdcall OpusWave06Probe(Ow6TitleMenu *menu, Ow6Gui *gui, float f, int n);
extern "C" int __stdcall ZeroCallMedium8Probe(Zc8AnmVm *vm, Zc8AnmLoaded *loaded, int spriteId,
    const Zc8Vec2 *pts, const unsigned int *colors, int count, Zc8AnmMgrLine *mgr, IDirect3DDevice9 *dev);
extern "C" int __stdcall TitleChildVmProbe(TitleMenuChildVms *menu, int slot, int scriptId, short frame)
{
    menu->SetChildFrame(slot, scriptId, frame);
    menu->SetChildFrame(slot + 1, -1, (short)(frame + 1));
    menu->SetChildSprite(scriptId, slot);
    menu->SetChildSprite(slot, scriptId + 2);
    return OpusWave06Probe(menu, reinterpret_cast<Ow6Gui *>(menu), (float)slot, scriptId)
        + ZeroCallMedium8Probe(0, 0, slot, 0, 0, scriptId, 0, 0);
}
