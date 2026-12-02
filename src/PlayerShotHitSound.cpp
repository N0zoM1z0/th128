#include "PlayerShotHitSound.hpp"
#include "SoundManager.hpp"
namespace th128 {
int __fastcall ClearShotHeightAndPlayHit(ShotSoundPlayer *, ShotSoundShot *shot, const ShotSoundPosition *) {
    shot->height = 0.0f;
    g_SoundManager.PlaySfxWithPan(21, g_ShotSoundPlayer->x);
    return 0;
}
}
#include "AnmManager.hpp"
#include "AngleMath.hpp"
namespace th128 {
int __fastcall ClearShotTrackedTargetA(ShotSoundPlayer *, ShotSoundShot *shot, const ShotSoundPosition *) {
    shot->trackedTarget = 0; shot->trackedTargetId = 0; return 0;
}
int __fastcall ClearShotTrackedTargetB(ShotSoundPlayer *, ShotSoundShot *shot, const ShotSoundPosition *) {
    shot->trackedTarget = 0; shot->trackedTargetId = 0; return 0;
}
int __fastcall ShotCallbackNoOp(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *) { return 0; }
int __fastcall SetShotVelocityYFromOptionVm(ShotSoundPlayer *player, ShotSoundShot *shot, const ShotSoundPosition *) {
    AnmId id = player->options[shot->definition->optionIndex].primaryVm;
    AnmVm *vm = g_AnmManager->GetVmById(id);
    shot->velocity.y = NormalizeAngle(NormalizeAngle(vm->floatVariables[0]));
    return 0;
}
}
