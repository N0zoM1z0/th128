#include "../src/EnemyFrame.hpp"

// Select the collector's independently realigned entry. The frame callback
// has its own aligned stack and therefore elides alignment in this callee.
extern "C" int __stdcall EnemyDamageCollectorProbe(const CoreFloat3 *position,
    const float *hitbox, int *special)
{
    return th128::CollectEnemyFrameDamage(position, hitbox, special);
}
