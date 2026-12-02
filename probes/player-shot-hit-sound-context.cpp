// Diagnostic context: exercise the real on-hit callback through its table slot.
#include "PlayerShotHitSound.hpp"
#include "SoundManager.hpp"
th128::ShotSoundCallback g_ShotSoundCallback = &th128::ClearShotHeightAndPlayHit;
extern "C" int __stdcall ShotSoundProbe(th128::ShotSoundPlayer *a, th128::ShotSoundShot *b, const th128::ShotSoundPosition *pos, int id) {
    g_SoundManager.PlaySfxWithPan(id, a->x);
    return g_ShotSoundCallback(a, b, pos);
}
