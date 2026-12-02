#include "PlayerShotHitSound.hpp"
#include "SoundManager.hpp"
namespace th128 {
int __fastcall ClearShotHeightAndPlayHit(ShotSoundPlayer *, ShotSoundShot *shot, const ShotSoundPosition *) {
    shot->height = 0.0f;
    g_SoundManager.PlaySfxWithPan(21, g_ShotSoundPlayer->x);
    return 0;
}
}
