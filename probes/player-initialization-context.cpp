#include "../src/EhBatchA.hpp"
#include "../src/OpusWave22.hpp"

extern "C" EbaPlayerObj *__stdcall PlayerInitializationProbe(th128::Ow22BulletManager *bullets) {
    if (bullets != 0)
        bullets->Initialize();
    return EbaCreatePlayer();
}
