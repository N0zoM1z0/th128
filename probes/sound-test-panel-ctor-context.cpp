#include "../src/SoundTestPanelCtor.hpp"
#include <new>
namespace th128 { SoundTestPanelState *g_SoundTestPanelState; }
extern "C" void *__stdcall SoundTestPanelCtorProbe(void *storage, int count)
{
    th128::SoundTestMeterSlot *meters = new th128::SoundTestMeterSlot[count];
    AnmVm *vms = new AnmVm[count];
    return new (storage) th128::SoundTestPanelState() + (meters != 0) + (vms != 0);
}
