// Table callbacks keep their __fastcall convention; StopVmById sees a runtime interrupt.
#include "../src/PlayerShotUpdate.hpp"
th128::ShotUpdateCallback g_ShotUpdateCallbacks[] = {
    &th128::UpdateDeceleratingShot
};
extern "C" int __stdcall PlayerShotUpdateProbe(th128::ShotUpdatePlayer *player,
    th128::ShotUpdateShot *shot, int index, short interrupt)
{
    g_AnmManager->StopVmById(shot->vm, interrupt);
    return g_ShotUpdateCallbacks[(unsigned int)index % 1](player, shot);
}
