#pragma once

#include "AnmManager.hpp"

namespace th128 {

// Partial view rooted at 0x004D2E68; the loading state is at 0x004D37A4.
struct LoadingScreenState {
    unsigned char unknown000[0x93C];
    int state;

    void Finish();
};

extern LoadingScreenState g_LoadingScreenState;
extern AnmId g_LoadingScreenVmA;
extern AnmId g_LoadingScreenVmB;
extern AnmId g_LoadingScreenVmC;
extern int g_LoadingScreenVisible;

} // namespace th128
