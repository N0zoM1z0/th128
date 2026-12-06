#pragma once

#include "OpusWave02.hpp"

namespace th128 {
// Callable view of the enemy data passed to the after-script table.
struct EnemyAfterScriptOwner : Ow2Enemy {
    int FireVolleyFromMatureBullets();
    int TurnNearbyBullets();
    int AccelerateNearbyBullets();
};
typedef int (EnemyAfterScriptOwner::*EnemyAfterScript)();
static_assert(sizeof(EnemyAfterScript) == 4, "plain callback table entry");
}
