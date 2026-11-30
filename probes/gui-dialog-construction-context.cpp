#include "../src/GuiDialogConstruction.hpp"
#include "../src/AnmHelpers.hpp"

extern "C" unsigned int __stdcall GuiDialogConstructionProbe(
    int index, AnmResource *resource, const ZunVec3 *position,
    int script, int state, unsigned int flags, AnmId *id) {
    th128::StartGuiDialog(index);
    AnmId created = resource->CreateVm(position, script, state, flags);
    AnmHelpers::DeleteVmByIdPtr(id);
    return created.id;
}
