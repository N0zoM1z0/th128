#include "BombState.hpp"
#include "GuiCoreWave.hpp"

int __stdcall AdvanceBombEffect(BombState *state);

int __fastcall TickBombState(void *context)
{
    BombState *state = static_cast<BombState *>(context);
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
