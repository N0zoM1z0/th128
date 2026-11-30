#include "BgmFadeDispatch.hpp"

namespace th128 {
void UpdateBgmFade() {
    if (g_BgmFadeView == 0)
        return;
    g_BgmFadeView->UpdateFadeOut();
    g_BgmFadeView->UpdateFadeIn();
    g_BgmFadeView->UpdateFadeHigh();
    g_BgmFadeView->UpdateFadeLow();
}
}
