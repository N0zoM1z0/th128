#include "OpusWave05.hpp"
#include <string.h>

namespace th128 {

// 0x0044DBB0: high-score list with optional name entry keyboard.
int __stdcall Ow5DrawHighScoreMenu(Ow5ScoreMenu *menu) {
    switch (menu->state) {
    case 2: {
        ZunVec3 pos;
        pos.x = 48.0f;
        pos.y = 160.0f;
        pos.z = 0.0f;
        int alpha = 255;
        int difficulty = g_Ow5Difficulty;
        g_AsciiInf->alternateMode = 1;
        for (int i = 0; alpha > 0x5F; i++) {
            if (menu->isViewingOnly != 0) {
                g_AsciiInf->color.value = ((alpha << 8 | alpha) << 8) | 0xFF0000FFU;
            } else {
                g_AsciiInf->color.value = (menu->cursor == i) ? 0xFFFFFFFFU : 0xFF404040U;
            }
#define OW5_ENTRY (g_Ow5ScoreFile->routes[g_Ow5Route].entries[difficulty][i])
            if (OW5_ENTRY.timestamp != 0) {
                struct tm *t = _localtime32((const __time32_t *)&OW5_ENTRY.timestamp);
                g_AsciiInf->CreateTextF(&pos, "%2d  %s  %9ld%d  %.4d/%.2d/%.2d %.2d:%.2d  %s  %2.1f%%",
                    i + 1, OW5_ENTRY.name, OW5_ENTRY.score, OW5_ENTRY.cont, t->tm_year + 1900, t->tm_mon + 1,
                    t->tm_mday, t->tm_hour, t->tm_min, g_Ow5StageNames[OW5_ENTRY.stage], (double)OW5_ENTRY.slowRate);
            } else {
                g_AsciiInf->CreateTextF(&pos, "%2d  %s  %9ld%d  ----/--/-- --:--  Stage -     ---%%",
                    i + 1, OW5_ENTRY.name, OW5_ENTRY.score, OW5_ENTRY.cont, (double)OW5_ENTRY.slowRate);
            }
#undef OW5_ENTRY
            pos.y = (float)(pos.y + 18.0);
            alpha -= 16;
        }
        if (menu->isViewingOnly == 0) {
            pos.x = 84.0f;
            g_AsciiInf->color.value = 0xFFFFFFFFU;
            pos.y = (float)(menu->cursor * 18.0 + 160.0);
            pos.z = 0.0f;
            g_AsciiInf->CreateTextF(&pos, "%s", menu->nameBuf);
            pos.x = (float)(menu->nameLen * 9 + 84.0);
            if (menu->nameLen == 8) {
                pos.x = (float)(pos.x - 9.0);
            }
            g_AsciiInf->color.value = 0xFFFFFF00U;
            g_AsciiInf->CreateTextF(&pos, "_");
            pos.x = 212.0f;
            pos.y = 360.0f;
            g_AsciiInf->color.value = 0xFFFFFFFFU;
            pos.z = 0.0f;
            for (int k = 0; k < 91; k++) {
                g_AsciiInf->color.value = (menu->kbCursor == k) ? 0xFFFFFF00U : 0xFF808080U;
                if (k < 88) {
                    g_AsciiInf->CreateTextF(&pos, "%c", g_Ow5KeyboardChars[k]);
                } else {
                    g_AsciiInf->CreateTextF(&pos, "%c", k == 88 ? 0x81 : (k != 89) + 0x7F);
                }
                if (k % 13 == 12) {
                    pos.x = 212.0f;
                    pos.y = (float)(pos.y + 16.0);
                } else {
                    pos.x = (float)(pos.x + 18.0);
                }
            }
            g_AsciiInf->color.value = 0xFFFFFFFFU;
        }
        break;
    }
    }
    return 1;
}

float __stdcall Ow5AngleDiff(float a, float b) {
    if (a - b > (double)3.1415927f) {
        return (float)(a - (b + (double)6.2831855f));
    }
    if (b - a > (double)3.1415927f) {
        return (float)(a - (b - (double)6.2831855f));
    }
    return a - b;
}

int Ow5ReplayManager::DrawSlowRate() {
    if (g_Ow5GameplayState != 0 && mode != 0 && mode == 1) {
        ZunVec3 pos;
        pos.x = 479.0f;
        pos.y = 450.0f;
        pos.z = 0.0f;
        int rate = slowRate;
        unsigned int color;
        if (rate < 30.0) {
            color = 0xFF5050FFU;
        } else if (rate < 50.0) {
            color = 0xFFA0A0FFU;
        } else {
            color = 0xFFFFFFFFU;
        }
        g_AsciiInf->color.value = color;
        g_AsciiInf->CreateTextF(&pos, "%3d", slowRate);
        g_AsciiInf->color.value = 0xFFFFFFFFU;
    }
    return 1;
}

Ow5MenuOwner::Ow5MenuOwner() {
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_Ow5MenuOwner = this;
}

} // namespace th128
