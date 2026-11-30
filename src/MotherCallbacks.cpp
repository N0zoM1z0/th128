#include "MotherCallbacks.hpp"
#include "CleanBatchC.hpp"

namespace th128 {

inline void EnsureMotherPauseVm(MotherAsciiState *ascii, const ZunVec3 *position) {
    AnmId *slot = &ascii->pauseVm;
    if (slot->id == 0) {
        AnmId created = ascii->resource->CreateVm(position, 22, 23, 0);
        *slot = created;
    }
}

int MotherDrawState::Draw() {
    if (stateA == 1) {
        AnmId created = resource->CreateVm(NULL, 0, 23, 0);
        vm = created;
        ++stateA;
    }
    if (stateB == 1) {
        ZunVec3 position;
        position.x = 480.0f;
        position.y = 392.0f;
        position.z = 0.0f;
        EnsureMotherPauseVm(g_MotherAsciiState, &position);
        ++stateB;
    }
    ++frameCount;
    return 1;
}

int __fastcall Ow23MotherCalc(void *arg) {
    return ((CbcPauseObj *)arg)->Close();
}

int __fastcall Ow23MotherDraw(void *arg) {
    return ((MotherDrawState *)arg)->Draw();
}

} // namespace th128
