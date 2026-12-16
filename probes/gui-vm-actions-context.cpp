#include "../src/GuiVmActions.hpp"
#include "../src/AnmHelpers.hpp"

extern "C" unsigned int __stdcall GuiVmActionsProbe(
    th128::GuiVmActionState *row, th128::GuiVmActionState *player,
    int index, AnmResource *resource, const ZunVec3 *position,
    int script, int state, unsigned int flags, AnmId *id) {
    row->CreateRowVm();
    player->ReplacePlayerVm(index);
    AnmHelpers::DeleteVmByIdPtr(id);
    return resource->CreateVmByScript(script, position, state, flags).id;
}
