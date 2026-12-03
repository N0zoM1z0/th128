#pragma once

#include "PlayerOptionOrbit.hpp"
#include "PlayerOptionFocus.hpp"

namespace th128 {
int UpdateWrappedPlayerOption(PlayerOptionOrbitState *option);
int UpdateOrbitingPlayerOption(PlayerOptionOrbitState *option);
int UpdateFocusedPlayerOption(PlayerOptionFocusState *option);
}
