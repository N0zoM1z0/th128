#pragma once
#include "BombState.hpp"
#include <string.h>

inline BombState::BombState()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_BombState = this;
}
