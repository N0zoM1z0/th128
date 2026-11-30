#pragma once

namespace th128 {

// Partial view rooted at 0x004B4CC0; allocation size and original name unknown.
struct GuiRewardState {
    int highScore;
    int score;
    unsigned char unknown008[0x34];
    int lives;
    int lifePieces;
    unsigned char unknown044[8];
    int rank;
    unsigned char unknown050[0x18];
    int field068;
    int field06C;
    unsigned char unknown070[0x0C];
    int extendIndex;
    unsigned char unknown080[0x10];
    unsigned int flags;

    void AddLife();
    void AddLifePieces(int amount);
};

extern GuiRewardState g_GuiRewardState;

} // namespace th128
