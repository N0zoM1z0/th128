#include "PlayerOptionDispatch.hpp"

namespace th128 {
int UpdateWrappedPlayerOption(PlayerOptionOrbitState *option)
{
    option->UpdateWrappedOrbit();
    return 0;
}

int UpdateOrbitingPlayerOption(PlayerOptionOrbitState *option)
{
    option->UpdateOrbit();
    return 0;
}

int UpdateFocusedPlayerOption(PlayerOptionFocusState *option)
{
    option->UpdateFocus();
    return 0;
}
}
