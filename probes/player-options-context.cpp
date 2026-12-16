#include "../src/PlayerStageReset.hpp"

extern "C" unsigned int __stdcall PlayerOptionsProbe(
    th128::PlayerStageResetState *player, th128::PlayerOptionResource *resource,
    int scriptIndex, int state, AnmId id, int interrupt,
    const ZunVec3 *position, unsigned int flags, th128::Ow2Gauge *gauge) {
    player->RebuildOptions();
    AnmId indicator = resource->CreateIndicatorVm(scriptIndex, state);
    AnmId option = resource->CreateVmByScript(scriptIndex, position, state, flags);
    g_AnmManager->StopVmById(id, (short)interrupt);
    return indicator.id + option.id + gauge->GetRank();
}
