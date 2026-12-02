#pragma once
#include "PlayerStageReset.hpp"
// Partial option view; original class and TU identity remain provisional.
namespace th128 {
struct PlayerOptionFocusPosition {
    int x, y;
    PlayerOptionFocusPosition &operator=(const PlayerOptionFocusPosition &other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }
};
struct PlayerOptionFocusState {
    unsigned char unknown000[0x54];
    PlayerOptionFocusPosition position;
    PlayerOptionFocusPosition previousPosition;
    unsigned char unknown064[8];
    PlayerOptionFocusPosition focusedOffset;
    unsigned char unknown074[0xB0 - 0x74];
    AnmId primaryVm;
    unsigned char unknown0B4[0xCC - 0xB4];
    int previousFocus;
    void UpdateFocus();
};
}
