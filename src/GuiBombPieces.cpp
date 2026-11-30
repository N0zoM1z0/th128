#include "GuiBombPieces.hpp"
#include "OpusWave08.hpp"

namespace th128 {

void AddTwoBombPieces() {
    if (g_Ow8Game.bombCount >= 9) {
        g_Ow8Game.bombPieces = 0;
        return;
    }
    g_Ow8Game.bombPieces += 2;
    if (g_Ow8Game.bombPieces >= 5) {
        g_Ow8Game.bombPieces = 0;
        Ow8AddBomb();
    }
    Ow8UpdateMeterB(g_Ow8Gui, g_Ow8Game.bombCount, g_Ow8Game.bombPieces);
}

} // namespace th128
