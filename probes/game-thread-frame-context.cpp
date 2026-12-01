#include "../src/GameThreadFrame.hpp"
#include "../src/EnemySpawn.hpp"
#include "../src/OpusWave10.hpp"

extern "C" int __stdcall GameThreadFrameProbe(
    th128::FrameThreadState *frame, const char *name, th128::EspSpawnData *spawn,
    EffMode558 *mode, int type, int duration, int p20, int p24, int p28, int priority) {
    ChainElem *entry = g_Chain->CreateAndRegisterCalc(
        th128::GameThreadFrameCallback, frame, 11);
    int result = entry->callback(entry->arg);
    th128::SpawnEnemy(name, spawn);
    AnmId id;
    id.id = p20;
    g_AnmManager->StopVmById(id, (short)duration);
    mode->SetMode558(type);
    th128::Ow10CreateScreenEffect(type, duration, p20, p24, p28, priority);
    return result;
}
