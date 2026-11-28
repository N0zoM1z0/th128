#include "OpusWave08.hpp"
#include <string.h>

namespace th128 {

int __stdcall Ow8PlayBgmFile(int param, const char *name) {
    char path[256];
    strcpy(path, name);
    char *ext = strrchr(path, '.');
    ext[1] = 'w';
    ext[2] = 'a';
    ext[3] = 'v';
    g_SoundManager.EnqueueBgmCommand(1, param, path);
    return 1;
}

int __stdcall Ow8PlayBgmAndMarkHeard(int index, const char *name) {
    char path[256];
    strcpy(path, name);
    char *ext = strrchr(path, '.');
    ext[1] = 'w';
    ext[2] = 'a';
    ext[3] = 'v';
    g_Ow8ScoreFile->bgmHeard[index] = 1;
    g_SoundManager.EnqueueBgmCommand(2, -1, path);
    return 0;
}

void Ow8BgmSetVolume(SoundManager *sound) {
    sound->EnqueueBgmCommand(8, 0, "SetVol");
}

void Ow8BgmUnpause() {
    g_SoundManager.EnqueueBgmCommand(7, 0, "UnPause");
}

void Ow8BgmPause() {
    g_SoundManager.EnqueueBgmCommand(6, 0, "Pause");
}

int Ow8BgmRestart() {
    if (g_Ow8SoundFlags & 0x10) {
        g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
    } else {
        g_SoundManager.EnqueueBgmCommand(3, 0, "dummy");
    }
    return 0;
}

int __stdcall Ow8BgmPlayHeard(int param, int index) {
    if (g_Ow8SoundFlags & 0x10) {
        g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
    }
    g_SoundManager.EnqueueBgmCommand(2, param, "dummy");
    g_Ow8ScoreFile->bgmHeard[index] = 1;
    return 0;
}

int __stdcall Ow8BgmFadeOut(float seconds) {
    float frames;
    if (g_Ow8TimeScale == 0.0f) {
        frames = seconds;
    } else if (g_Ow8TimeScale > 1.0f) {
        frames = seconds;
    } else {
        frames = seconds / g_Ow8TimeScale;
    }
    g_SoundManager.EnqueueBgmCommand(5, (int)frames, "");
    return 0;
}

void Ow8AddBomb() {
    g_Ow8Game.bombCount++;
    if (g_Ow8Game.bombCount > 9) {
        g_Ow8Game.bombCount = 9;
    } else {
        g_SoundManager.PlaySfx(0x30);
    }
    Ow8UpdateMeterB(g_Ow8Gui, g_Ow8Game.bombCount, g_Ow8Game.bombPieces);
}

} // namespace th128
