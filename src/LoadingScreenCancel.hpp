#pragma once
#include "LoadingScreenCleanup.hpp"

namespace th128 {
extern AnmId g_LoadingScreenVms[3];
struct LoadingScreenCancelView : LoadingScreenState {
    void Cancel();
};
}
