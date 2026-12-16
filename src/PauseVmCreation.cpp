#include "PauseVmCreation.hpp"
#include "MotherCallbacks.hpp"

namespace th128 {

void __stdcall EnsurePauseVm(float x, float y) {
    ZunVec3 position;
    position.x = x;
    position.y = y;
    position.z = 0.0f;
    MotherAsciiState *ascii = g_MotherAsciiState;
    if (ascii->pauseVm.id == 0) {
        AnmId created = ascii->resource->CreateVmByScript(22, &position, 23, 0);
        ascii->pauseVm = created;
    }
}

} // namespace th128
