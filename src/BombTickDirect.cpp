#include "BombState.hpp"
#include "GuiCoreWave.hpp"

int __stdcall AdvanceBombEffect(BombState *state);

// 0x004078B0: the bomb tick body compiled as an ordinary direct-call
// function (no chain registration), so it receives the state in EAX.
int TickBombStateDirect(BombState *state)
{
    if (state->active != 0)
    {
        switch (state->active)
        {
        case 1:
            if (th128::g_GcwGrazeA + th128::g_GcwGrazeB * 2 == 0 &&
                AdvanceBombEffect(state))
            {
                state->active = 0;
                return 1;
            }
            break;
        }
        state->timer14.Increment();
    }
    return 1;
}
