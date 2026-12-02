#include "../src/FreezePulse.hpp"
#include "SoundManager.hpp"
extern "C" int __stdcall FreezePulseGenericProbe(th128::FreezePulse *pulse, AnmId id, short interrupt,
    int sound, AnmManager *manager, CoreMotionState *motion)
{
    motion->StepPosition();
    int found = manager->GetVmById(id) != 0;
    g_AnmManager->StopVmById(id, interrupt);
    g_SoundManager.PlaySfx(sound);
    return pulse->Update() + found;
}
