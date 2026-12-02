// Exercise table callbacks and GetVmById on an independently supplied manager.
#include "PlayerShotHitSound.hpp"
#include "SoundManager.hpp"
th128::ShotSoundCallback g_ShotSoundCallbacks[] = {
    &th128::ClearShotHeightAndPlayHit, &th128::ClearShotTrackedTargetA,
    &th128::ClearShotTrackedTargetB, &th128::ShotCallbackNoOp,
    &th128::SetShotVelocityYFromOptionVm
};
extern "C" int __stdcall ShotSoundProbe(th128::ShotSoundPlayer *a, th128::ShotSoundShot *b, const th128::ShotSoundPosition *pos, int id, AnmManager *other) {
    g_SoundManager.PlaySfxWithPan(id, a->x);
    AnmVm *vm = other->GetVmById(a->options[0].primaryVm);
    int result = vm ? (int)vm->id : 0;
    return result + g_ShotSoundCallbacks[(unsigned int)id % 5](a,b,pos);
}
