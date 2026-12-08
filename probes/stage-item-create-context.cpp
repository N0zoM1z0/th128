// The stage game wave and clean batch E contexts plus the item manager Create.
#include "../src/StageGameWave.hpp"
namespace th128 { SgwItemMgr *CreateItemManager(); }
extern "C" int __stdcall StageGameWaveProbe(int selector, int arg);
extern "C" int __stdcall CleanBatchEProbe(void **args, int mode);
extern "C" int __stdcall StageItemCreateProbe(void **args, int mode)
{
    th128::SgwItemMgr *items = th128::CreateItemManager();
    return StageGameWaveProbe(mode, (int)items) + CleanBatchEProbe(args, mode);
}
