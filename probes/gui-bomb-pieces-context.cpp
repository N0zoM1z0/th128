#include "../src/GuiBombPieces.hpp"
#include "../src/OpusWave08.hpp"

SoundManager g_SoundManager;
SfxDesc g_SfxTable[80];
SoundManager *g_GuiBombProbeSoundManager = &g_SoundManager;

extern "C" void __stdcall GuiBombPiecesProbe(int sound) {
    th128::AddTwoBombPieces();
    g_SoundManager.PlaySfx(sound);
}
