#include "../src/PlayerStageReset.hpp"
#include "../src/AnmHelpers.hpp"

extern "C" void __stdcall PlayerStageResetProbe(AnmId *id) {
    th128::ResetFramePlayerState();
    AnmHelpers::DeleteVmByIdPtr(id);
}
