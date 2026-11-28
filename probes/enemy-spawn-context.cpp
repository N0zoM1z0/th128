#include "../src/EnemySpawn.hpp"
#include <windows.h>

namespace th128 {

EspEnemyManager *g_EspEnemyManager;
int g_EspDifficulty;
float g_EspGameSpeed;
volatile int g_EspSink;

__declspec(noinline) EspEnemy::EspEnemy(const char *subName) {
    const char *volatile *p = &subName;
    this->hp = (int)(*p)[0];
    Sleep(1);
    this->maxHp = this->hp;
}

__declspec(noinline) void EspVec3::UpdatePos() {
    volatile float v = this->x;
    Sleep(1);
    g_EspSink += (int)v;
}

} // namespace th128

extern "C" int __stdcall EnemySpawnProbe(const char *sub, th128::EspSpawnData *d) {
    void (th128::EspVec3::*ufn)() = &th128::EspVec3::UpdatePos;
    th128::EspVec3 v;
    (v.*ufn)();
    th128::EspEnemy *a = th128::SpawnEnemy(sub, d);
    th128::EspEnemy *b = th128::SpawnEnemy(sub, d);
    return (int)a + (int)b;
}
