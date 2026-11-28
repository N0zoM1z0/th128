#pragma once

#include "SoundManager.hpp"

namespace th128 {

// ---- 0x00434880 / 0x00434970: play a stage BGM by its .wav name ----
struct Ow8ScoreFile {
    unsigned char pad0000[0x338E];
    unsigned char bgmHeard[32]; // +0x338E
};
extern Ow8ScoreFile *g_Ow8ScoreFile; // 0x004B8A88

int __stdcall Ow8PlayBgmFile(int param, const char *name);
int __stdcall Ow8PlayBgmAndMarkHeard(int index, const char *name);

// ---- BGM command wrappers ----
extern unsigned int g_Ow8SoundFlags;  // 0x004D3068
extern float g_Ow8TimeScale;          // 0x004B6F58
void Ow8BgmSetVolume(SoundManager *sound);           // 0x0044F540
void Ow8BgmUnpause();                                // 0x00439EB0
void Ow8BgmPause();                                  // 0x00439F30
int Ow8BgmRestart();                                 // 0x004349F0
int __stdcall Ow8BgmPlayHeard(int param, int index); // 0x00434900
int __stdcall Ow8BgmFadeOut(float seconds);          // 0x00434A20

// ---- 0x004270C0: collect a bomb piece ----
struct Ow8MeterOwner;
struct Ow8GameGlobals {
    unsigned char pad00[0x44];
    int bombCount;   // +0x44 (0x004B4D04)
    int bombPieces;  // +0x48 (0x004B4D08)
};
extern Ow8GameGlobals g_Ow8Game; // 0x004B4CC0
extern Ow8MeterOwner *g_Ow8Gui;       // 0x004B8950
void __stdcall Ow8UpdateMeterB(Ow8MeterOwner *obj, int fullCount, int partial); // 0x0041FD50
void Ow8AddBomb();

} // namespace th128
