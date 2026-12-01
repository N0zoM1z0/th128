#include "../src/EnemyFrame.hpp"
#include "../src/AnmResource.hpp"
extern "C" int __stdcall EnemyCollisionCircleProbe(const CoreFloat3 *position,
    float radius) {
    return th128::g_EnemyFramePlayer->CollideCircle(position, radius);
}
extern "C" int __stdcall EnemyCollisionBoxProbe(const CoreFloat3 *position,
    float angle, float width, float length) {
    return th128::g_EnemyFramePlayer->CollideBox(position, angle, width, length);
}

extern "C" void __stdcall EnemyPlayerHitProbe(th128::EnemyFramePlayer *player) {
    player->ApplyCollisionHit();
}

extern "C" AnmId __stdcall EnemyHitCreateVmProbe(AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags) {
    return resource->CreateVm(position, script, state, flags);
}
