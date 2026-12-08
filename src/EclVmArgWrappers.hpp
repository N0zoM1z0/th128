#pragma once
#include "EclVmRun.hpp"
#include "EclVmHelpers.hpp"

namespace th128 {
// Argument readers of the active ECL context, forwarded from the VM (+0x04).
struct EclRunVmArgs : EclRunVm {
    int GetIntArg(int argIndex);        // 0x00414370
};
}
struct EclVmArgs : EclVm {
    float GetFloatArg(int argIndex);    // 0x004143C0
    float *GetFloatArgPtr(int argIndex); // 0x004143D0
};
