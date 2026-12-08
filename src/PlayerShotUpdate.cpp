#include "PlayerShotUpdate.hpp"
#include "BombGridReset.hpp"

namespace th128 {

// 0x00440580: slow the shot down; once it stops, retire it and leave an item burst.
int __fastcall UpdateDeceleratingShot(ShotUpdatePlayer *, ShotUpdateShot *shot)
{
    if (shot->state == 2)
        return 0;
    if (shot->speed > 0.0f) {
        shot->speed -= (double)0.1f;
        return 0;
    }
    shot->state = 2;
    g_AnmManager->StopVmById(shot->vm, 2);
    g_BombItemEmitter->Emit(&shot->position, 12.0f, 1.4f, 15, 4, 0);
    return 0;
}

}
