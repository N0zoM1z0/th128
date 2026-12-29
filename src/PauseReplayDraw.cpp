#include "AnmManager.hpp"
#include "AnmVm.hpp"
#include "AsciiInf.hpp"
#include "AsciiScreenDraw.hpp"
#include "OpusWave19.hpp"
#include "ReplayInitBatch.hpp"

#include <time.h>

extern AnmVm *g_PauseHeaderTarget;              // 0x004D302C
extern const char *g_PauseRankNames[];          // 0x004B1D38
extern const char *g_PauseStageNames[];         // 0x004B1DB0

namespace th128 {
namespace {
// Draw view of the pause menu object registered by Ow19TimedPair.
struct PauseDraw
{
    unsigned char unknown000[4];
    int state;                                  // +0x04
    unsigned char unknown008[0x14 - 0x08];
    int timer;                                  // +0x14
    unsigned char unknown018[0x38 - 0x18];
    int cursor;                                 // +0x38
    unsigned char unknown03C[0x1EC - 0x3C];
    AnmId headerVm;                             // +0x1EC
    unsigned char unknown1F0[0x1F8 - 0x1F0];
    int nameDone;                               // +0x1F8
    unsigned char unknown1FC[0x204 - 0x1FC];
    AsReplaySlot *replays[25];                  // +0x204
};

__forceinline AnmVm *FindVm(AnmId &id)
{
    AnmVm *const vm = g_AnmManager->GetVmById(id);
    if (vm == 0)
        id.id = 0;
    return vm;
}

__forceinline AnmVm *FindScriptChild(AnmVm *vm, int script)
{
    for (AnmVmListNode *node = &vm->childNode; node != 0; node = node->next)
        if (node->vm->anmScriptIndex == script)
            return node->vm;
    return 0;
}

__forceinline void SetRowColor(bool selected)
{
    g_AsciiInf->color.value = selected ? 0xffffff00u : 0xff808080u;
}
}

// 0x00436A10: the pause menu's replay list, name entry and score ranking.
int __stdcall Ow19DrawTimedPair(void *pair)
{
    PauseDraw *const pause = reinterpret_cast<PauseDraw *>(pair);
    g_AsciiInf->alternateMode = 1;
    if (FindVm(pause->headerVm) != 0) {
        AnmVm *const header = FindVm(pause->headerVm);
        AnmVm *const child = FindScriptChild(header, 0x50);
        if (child != 0)
            g_PauseHeaderTarget->color = child->color | 0xff000000;
    }

    switch (pause->state) {
    case 9:
    case 17:
    case 25: {
        ZunVec3 pos;
        pos.x = 144.0f;
        pos.y = 64.0f;
        pos.z = 0.0f;
        for (int i = 0; i < 25; ++i) {
            SetRowColor(pause->cursor == i);
            if (pause->replays[i] != 0) {
                AsReplayHeader *const header = pause->replays[i]->header;
                struct tm *const t = _localtime64(&header->timestamp);
                g_AsciiInf->CreateTextF(&pos, "%2d %s %.2d/%.2d/%.2d %8d%d %s %s", i + 1,
                    header->name, t->tm_year % 100, t->tm_mon + 1, t->tm_mday, header->score,
                    header->lastDigit, g_PauseRankNames[header->route],
                    g_PauseStageNames[header->difficulty]);
            } else {
                g_AsciiInf->CreateTextF(&pos, "%2d -------- --/--/-- --------- - ------", i + 1);
            }
            pos.y = (float)(pos.y + 15.0);
        }
        g_AsciiInf->color.value = 0xffffffffu;
        break;
    }
    case 10:
    case 18:
    case 26: {
        const int row = pause->cursor;
        const int timer = pause->timer;
        ZunVec3 pos;
        pos.z = 0.0f;
        if (timer < 10) {
            const double base = row * 15.0 + 64.0;
            pos.y = (float)((224.0 - base) * timer / 10.0 + base);
        } else {
            pos.y = 224.0f;
        }
        pos.x = 198.0f;
        AsDrawNameEntry(reinterpret_cast<AsNameEntry *>(pause), pos);
        pos.x = 144.0f;
        AsReplayHeader *const header = g_AsReplayMgr->curHeader;
        struct tm *const t = _localtime64(&header->timestamp);
        g_AsciiInf->CreateTextF(&pos, "%2d          %.2d/%.2d/%.2d %8d%d %s %s", row + 1,
            t->tm_year % 100, t->tm_mon + 1, t->tm_mday, g_RibGameState.score,
            g_RibGameState.field68, g_PauseRankNames[g_RibGameState.rank],
            g_PauseStageNames[g_RibGameState.stageNum]);
        break;
    }
    case 19:
    case 27: {
        ZunVec3 pos;
        pos.x = 144.0f;
        int row = pause->cursor;
        pos.z = 0.0f;
        pos.y = 64.0f;
        g_AsciiInf->CreateTextF(&pos, "            Score Ranking!!");
        pos.y = (float)(row * 18.0 + 96.0);
        pos.x = 171.0f;
        if (pause->nameDone == 0)
            AsDrawNameEntry(reinterpret_cast<AsNameEntry *>(pause), pos);
        else
            row = -1;
        pos.x = 144.0f;
        pos.y = 96.0f;
        for (int i = 0; i < 10; ++i) {
            SetRowColor(i == row);
#define PAUSE_SCORE (*g_AsScoreData->routes[g_RibGameState.route].Entry(g_RibGameState.rank, i))
            if (PAUSE_SCORE.timestamp != 0) {
                struct tm *const t = g_AsScoreData->routes[g_RibGameState.route].EntryTime(g_RibGameState.rank, i);
                g_AsciiInf->CreateTextF(&pos, "%2d %s %.9ld%d %.2d/%.2d/%.2d %s", i + 1,
                    PAUSE_SCORE.name, PAUSE_SCORE.score, PAUSE_SCORE.cont, t->tm_year % 100,
                    t->tm_mon + 1, t->tm_mday, g_PauseStageNames[PAUSE_SCORE.stage]);
            } else {
                g_AsciiInf->CreateTextF(&pos, "%2d %s %.9ld%d --/--/-- -----", i + 1,
                    PAUSE_SCORE.name, PAUSE_SCORE.score, PAUSE_SCORE.cont);
            }
#undef PAUSE_SCORE
            pos.y = (float)(pos.y + 18.0);
        }
        g_AsciiInf->color.value = 0xffffffffu;
        break;
    }
    }
    g_AsciiInf->alternateMode = 0;
    return 1;
}
}
