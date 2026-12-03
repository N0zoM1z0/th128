#pragma once
#include <windows.h>

namespace th128 {
// View at the same base as the loading screen and fog helpers.
struct SupervisorLocks {
    unsigned char unknown000[0x590];
    unsigned int flags;
    unsigned char unknown594[0x810 - 0x594];
    CRITICAL_SECTION sections[12];

    void InitializeLocks();
    void DeleteLocks();
};
}
