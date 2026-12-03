#include "PlayerOptionDispatch.hpp"

namespace th128 {
PlayerStageResetState *g_PlayerStageReset;
PlayerOptionOrbitOwner *g_PlayerOptionOrbit;
}
AnmManager *g_AnmManager;

extern "C" int __stdcall PlayerOptionDispatchProbe(th128::PlayerOptionOrbitState *wrapped,
    th128::PlayerOptionOrbitState *orbiting, th128::PlayerOptionFocusState *focused)
{
    const int wrappedStatus = th128::UpdateWrappedPlayerOption(wrapped);
    const int orbitStatus = th128::UpdateOrbitingPlayerOption(orbiting);
    const int focusStatus = th128::UpdateFocusedPlayerOption(focused);
    return wrappedStatus + orbitStatus + focusStatus;
}
