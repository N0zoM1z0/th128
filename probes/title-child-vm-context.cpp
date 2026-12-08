#include "../src/OpusWave06.hpp"
namespace th128 { struct TitleMenuChildVms : Ow6TitleMenu { void SetChildFrame(int slot, int scriptId, short frame); }; }
extern "C" int __stdcall OpusWave06Probe(th128::Ow6TitleMenu *menu, th128::Ow6Gui *gui, float f, int n);
extern "C" int __stdcall TitleChildVmProbe(th128::TitleMenuChildVms *menu, int slot, int scriptId, short frame)
{
    menu->SetChildFrame(slot, scriptId, frame);
    menu->SetChildFrame(slot + 1, -1, (short)(frame + 1));
    return OpusWave06Probe(menu, reinterpret_cast<th128::Ow6Gui *>(menu), (float)slot, scriptId);
}
