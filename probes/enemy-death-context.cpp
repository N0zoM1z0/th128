#include "../src/EnemyDeath.hpp"
extern "C" AnmId __stdcall EnemyWorldAnimationProbe(
    th128::EnemyWorldAnimationResource *resource, int state, int script,
    const CoreFloat3 *position) {
    return resource->Create(state, script, position);
}
extern "C" void __stdcall EnemyDropProbe(DropArea *area,
    const th128::EnemyDropPosition *position) {
    th128::EmitAllEnemyDrops(area, position);
}
