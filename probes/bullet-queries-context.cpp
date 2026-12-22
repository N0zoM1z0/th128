// Neither query has a caller in the game; keep their arguments live here.
#include "../src/AnmVm.hpp"

namespace th128 {
struct BulletFrameOwner;
int __stdcall DrawBulletLayer(void *object, int layer);
BulletFrameOwner *__stdcall CollectBulletsInRect(void *object, const ZunVec3 *origin,
    const ZunVec3 *size, float angle);
}

extern "C" int __stdcall BulletQueriesProbe(void *manager, int layer, const ZunVec3 *origin,
    const ZunVec3 *size, float angle)
{
    return th128::DrawBulletLayer(manager, layer)
        + (th128::CollectBulletsInRect(manager, origin, size, angle) != 0);
}
