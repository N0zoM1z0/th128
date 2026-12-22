// The initializer has no caller in the game; keep its arguments live here.
#include "../src/PlayerShotPool.hpp"
#include "../src/PlayerUpdate.hpp"

namespace th128 {
int __stdcall InitializePlayerShot(PlayerShotSlot *shot, const ZunVec3 *origin,
    const PlayerShotDefinition *definition, int tick);
}

extern "C" int __stdcall PlayerShotInitProbe(th128::PlayerShotSlot *shot,
    const ZunVec3 *origin, const th128::PlayerShotDefinition *definition, int tick)
{
    return th128::InitializePlayerShot(shot, origin, definition, tick);
}
