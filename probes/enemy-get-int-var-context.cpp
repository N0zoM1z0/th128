#include "EnemyGetFloatVar.hpp"
#include "OpusWave02.hpp"
#include "Rng.hpp"

namespace th128 {
// The target getter's address is retained by the enemy variable interface.
int (EgfEnemy::* volatile g_EnemyGetIntVarEntry)(int) = &EgfEnemy::GetIntVar;
}

extern "C" int __stdcall EnemyGetIntVarProbe(th128::EgfEnemy *enemy, int varId,
                                              Rng *rng, th128::Ow2Gauge *gauge) {
    // Keep the real providers callable on independent objects in this small link.
    const int value = (enemy->*th128::g_EnemyGetIntVarEntry)(varId);
    return value + (int)rng->GetFloat() + (int)rng->GetFloatSigned() + gauge->GetRank();
}
