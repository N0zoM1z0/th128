// Manager-style virtual dispatch over the beam spawn slot.
#include "../src/LaserBeam.hpp"
th128::LaserBeamSpawn *volatile g_LaserBeamSpawnView;
extern "C" int __stdcall LaserBeamProbe(const th128::LaserBeamParams *params)
{
    g_LaserBeamSpawnView = new th128::LaserBeamSpawn();
    return g_LaserBeamSpawnView->Spawn(params);
}
