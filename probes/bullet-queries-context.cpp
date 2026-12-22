// Neither query has a caller in the game; keep their arguments live here.
#include "../src/AnmVm.hpp"

namespace th128 {
struct BulletFrameOwner;
int __stdcall DrawBulletLayer(void *object, int layer);
BulletFrameOwner *__stdcall CollectBulletsInRect(void *object, const ZunVec3 *origin,
    const ZunVec3 *size, float angle);
int __stdcall CancelBulletsInQueryRect(void *object);
int __stdcall WeighBulletsNear(void *object, const ZunVec3 *point, float radius);
}

extern "C" int __stdcall BulletQueriesProbe(void *manager, int layer, const ZunVec3 *origin,
    const ZunVec3 *size, float angle)
{
    return th128::DrawBulletLayer(manager, layer)
        + (th128::CollectBulletsInRect(manager, origin, size, angle) != 0)
        + th128::CancelBulletsInQueryRect(manager)
        + th128::WeighBulletsNear(manager, origin, angle);
}
