#include "LoadingScreenCancel.hpp"

namespace th128 {
void LoadingScreenCancelView::Cancel()
{
    if (state == 1) {
        g_AnmManager->StopVmById(g_LoadingScreenVms[0], 2);
        g_AnmManager->StopVmById(g_LoadingScreenVms[1], 2);
        g_AnmManager->StopVmById(g_LoadingScreenVms[2], 2);
        for (int i = 0; i < 3; ++i)
            g_LoadingScreenVms[i].id = 0;
        state = 2;
    }
    if (g_LoadingScreenVisible != 0)
        g_LoadingScreenVisible = 0;
}
}
