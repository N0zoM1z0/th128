#include "DebugMenu.hpp"
#include "CleanBatchD.hpp"
#include "EnemySpawn.hpp"
extern "C" unsigned int __stdcall ActorControlProbe(
    th128::PlayerStageResetState *, th128::PlayerOptionResource *, int, int,
    AnmId, int, const ZunVec3 *, unsigned int, th128::Ow2Gauge *, th128::EnemyClearManager *);
extern "C" int __stdcall DebugMenuLoadProbe(th128::DebugMenu *menu,
    th128::PlayerStageResetState *player, th128::PlayerOptionResource *resource,
    int script, int state, AnmId id, int interrupt, const ZunVec3 *position,
    unsigned int flags, th128::Ow2Gauge *gauge, th128::EnemyClearManager *enemy,
    ThreadInf *thread, ThreadStartRoutine entry, void *arg, MenuCursor *cursor,
    int value, EffInputStateMini *input, const char *subName, th128::EspSpawnData *spawnData,
    EffMode558 *mode, int modeValue)
{
    unsigned int result = ActorControlProbe(player, resource, script, state, id, interrupt, position, flags, gauge, enemy);
    result += cursor->Move(value);
    result += reinterpret_cast<EffCursorMini *>(cursor)->ClampSet(value);
    thread->Start(entry, arg);
    input->UpdateRepeatMasks();
    result += th128::SpawnEnemy(subName, spawnData) != 0;
    mode->SetMode558(modeValue);
    CbdReg411040(reinterpret_cast<CbdChainOwner *>(menu));
    return th128::LoadDebugMenuScript() + menu->Update() + result;
}
