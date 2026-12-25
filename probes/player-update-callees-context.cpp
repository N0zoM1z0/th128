// The sound stop, the laser cancels, the item emission and the two player
// subsystems have other callers in the game, so the player update may not fix
// their arguments or calling conventions.
#include "../src/BombGridReset.hpp"
#include "../src/LaserMotherHelpers.hpp"
#include "../src/PlayerUpdate.hpp"
#include "../src/SoundManager.hpp"

namespace th128
{
int __fastcall PlayerUpdateCallback(void *player);
int __stdcall UpdatePlayerActiveSystem(PlayerUpdateState *player);
int __stdcall UpdatePlayerSharedSystem(PlayerUpdateState *player);
}

typedef int(__stdcall *PlayerSystemFunction)(th128::PlayerUpdateState *);
PlayerSystemFunction volatile g_PlayerSystemProbe[2];
struct PlayerCalleesProbeInput
{
    BombItemEmitter *emitter;
    const ZunVec3 *position;
    const LmVec3 *center;
    float width, height;
    int first, second, third;
};
PlayerCalleesProbeInput *volatile g_PlayerCalleesProbeInput;

extern "C" int(__stdcall *__stdcall PlayerUpdateCalleesProbe())(th128::PlayerUpdateState *)
{
    g_PlayerSystemProbe[0] = th128::UpdatePlayerActiveSystem;
    g_PlayerSystemProbe[1] = th128::UpdatePlayerSharedSystem;
    const PlayerCalleesProbeInput *const input = g_PlayerCalleesProbeInput;
    g_SoundManager.StopSfx(input->first);
    LmLaserMgr::CancelInCircle(input->center, input->width, input->first, input->second);
    LmLaserMgr::CancelAll(input->first, input->second);
    input->emitter->Emit(input->position, input->width, input->height, input->first, input->second, input->third);
    return reinterpret_cast<PlayerSystemFunction>(&th128::PlayerUpdateCallback);
}
