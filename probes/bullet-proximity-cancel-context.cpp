#include "../src/OpusWave02.hpp"

extern "C" int __stdcall BulletProximityCancelProbe(th128::Ow2Enemy *enemy)
{
    return enemy->CancelNearbyBullets();
}
