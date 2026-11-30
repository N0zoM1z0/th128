#pragma once

namespace th128 {

// Partial view rooted at 0x004B4CC0; allocation size and original name unknown.
struct GuiRewardState {
    unsigned char unknown000[0x3C];
    int lives;
    int lifePieces;

    void AddLife();
    void AddLifePieces(int amount);
};

extern GuiRewardState g_GuiRewardState;

} // namespace th128
