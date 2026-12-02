#include "PlayerOptionFocus.hpp"
namespace th128 {
void PlayerOptionFocusState::UpdateFocus()
{
    int focused = g_PlayerStageReset->focused;
    if (focused == 0)
    {
        if (previousFocus != 0)
            g_AnmManager->StopVmById(primaryVm, 6);
        focusedOffset = previousPosition;
    }
    else
    {
        if (previousFocus == 0)
            g_AnmManager->StopVmById(primaryVm, 3);
        position = focusedOffset;
    }
    previousFocus = focused;
}
}
