#include "TitleReplayDetail.hpp"

#include "AsciiScreenDraw.hpp"
#include "CleanBatchL.hpp"
#include "OpusWave05.hpp"
#include "PlayerReplayHelpers.hpp"
#include "ReplayInitBatch.hpp"
#include "TitleArchiveHelpers.hpp"

#include <time.h>

namespace th128 {

#pragma pack(push, 4)
struct TitleReplayDetailHeader {
    char name[12];
    __int64 timestamp;
    int score;
    unsigned char pad18[0x54 - 0x18];
    float slowRate;
    int pad58;
    int route;
    int pad60;
    int difficultyNameIndex;
    int routeNameIndex;
    int lastDigit;
};
#pragma pack(pop)

struct TitleReplayDetailSlot {
    unsigned char pad00[0x1c];
    TitleReplayDetailHeader *header;
    unsigned char pad20[0x3bc - 0x20];
    unsigned int tag;

    RibStageHeader *GetStage(int route, int index) {
        return reinterpret_cast<CblScoreTable *>(this)->GetStageValue(route, index);
    }
};

static_assert(offsetof(TitleReplayDetailHeader, timestamp) == 0x0C, "replay timestamp offset");
static_assert(offsetof(TitleReplayDetailHeader, route) == 0x5C, "replay stage route offset");
static_assert(offsetof(TitleReplayDetailSlot, header) == 0x1C, "replay header pointer offset");
static_assert(offsetof(TitleReplayDetailSlot, tag) == 0x3BC, "replay tag offset");

const char *g_TitleReplayDetailFormats[4] = { // 0x004B7548
    "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %8d%d %s %s %2.1f%%",
    "No.%.2d -------- --/--/-- --:-- --------- ------- ------ ---%%",
    "%s  %s %.2d/%.2d/%.2d %.2d:%.2d %8d%d %s %s %2.1f%%",
    "User  -------- --/--/-- --:-- --------- ------- ------ ---%%",
};

int TitleReplayDetail::Draw()
{
    switch (state) {
    case 2: {
        ZunVec3 pos;
        g_AsciiInf->alternateMode = 1;
        pos.x = 58.0f;
        const int first = page * 25;
        pos.y = 80.0f;
        pos.z = 0.0f;
        int i = first;
        if (i < (page + 1) * 25) {
            TitleReplayDetailSlot **slot = slots + i;
            do {
                g_AsciiInf->color.value = (cursor == i % 25) ? 0xffffff00u : 0xff808080u;
                if (*slot != 0) {
                    TitleReplayDetailHeader *hdr = (*slot)->header;
                    struct tm *t = _localtime64(&hdr->timestamp);
                    if (page == 0) {
                        g_AsciiInf->CreateTextF(&pos, g_TitleReplayDetailFormats[0], i + 1, hdr->name,
                            t->tm_year % 100, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min,
                            hdr->score, hdr->lastDigit, g_AsRouteNames[hdr->difficultyNameIndex],
                            g_AsDiffNames[hdr->routeNameIndex], (double)hdr->slowRate);
                    } else {
                        *reinterpret_cast<unsigned int *>(g_PrTagBuf) = (*slot)->tag;
                        g_PrTagBuf[4] = '\0';
                        g_AsciiInf->CreateTextF(&pos, g_TitleReplayDetailFormats[2], g_PrTagBuf, hdr->name,
                            t->tm_year % 100, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min,
                            hdr->score, hdr->lastDigit, g_AsRouteNames[hdr->difficultyNameIndex],
                            g_AsDiffNames[hdr->routeNameIndex], (double)hdr->slowRate);
                    }
                } else {
                    g_AsciiInf->CreateTextF(&pos, g_TitleReplayDetailFormats[page != 0 ? 3 : 1], i + 1);
                }
                pos.y = (float)(pos.y + 15.0);
                ++slot;
            } while (++i < (page + 1) * 25);
        }
        g_AsciiInf->color.value = 0xffffffffu;
        g_AsciiInf->alternateMode = 0;
        break;
    }
    case 4: {
        ZunVec3 pos;
        pos.x = 58.0f;
        TitleReplayDetailHeader *hdr = slots[selectedSlot]->header;
        pos.y = 80.0f;
        pos.z = 0.0f;
        if (slideTimer < 10) {
            pos.y = (float)(((double)((selectedSlot % 25) * 15) * (10.0 - slideTimerF)) / 10.0 + 80.0);
        }
        g_AsciiInf->alternateMode = 1;
        struct tm *t = _localtime64(&hdr->timestamp);
        if (page == 0) {
            g_AsciiInf->CreateTextF(&pos, g_TitleReplayDetailFormats[0], selectedSlot + 1, hdr->name,
                t->tm_year % 100, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min,
                hdr->score, hdr->lastDigit, g_AsRouteNames[hdr->difficultyNameIndex],
                g_AsDiffNames[hdr->routeNameIndex], (double)hdr->slowRate);
        } else {
            *reinterpret_cast<unsigned int *>(g_PrTagBuf) = slots[selectedSlot]->tag;
            g_PrTagBuf[4] = '\0';
            g_AsciiInf->CreateTextF(&pos, g_TitleReplayDetailFormats[2], g_PrTagBuf, hdr->name,
                t->tm_year % 100, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min,
                hdr->score, hdr->lastDigit, g_AsRouteNames[hdr->difficultyNameIndex],
                g_AsDiffNames[hdr->routeNameIndex], (double)hdr->slowRate);
        }
        if (slideTimer >= 10) {
            pos.x = 220.0f;
            pos.y = 160.0f;
            if (hdr->route <= 5) {
                for (int i = 0; i < 3; ++i) {
                    RibStageHeader *stage = slots[selectedSlot]->GetStage(hdr->route, i);
                    g_AsciiInf->color.value = (cursor == i) ? 0xffffff00u : 0xff808080u;
                    if (stage == 0) {
                        g_AsciiInf->CreateTextF(&pos, "%s  ---------", g_Ow5StageNames[i + 1]);
                    } else if (i < 2 && slots[selectedSlot]->GetStage(hdr->route, i + 1) != 0) {
                        RibStageHeader *next = slots[selectedSlot]->GetStage(hdr->route, i + 1);
                        g_AsciiInf->CreateTextF(&pos, "%s  %8d%d", g_Ow5StageNames[TaRouteStageToIndex(hdr->route, i)],
                            next->score, next->field20);
                    } else if (slots[selectedSlot]->GetStage(hdr->route, i) != 0) {
                        g_AsciiInf->CreateTextF(&pos, "%s  %8d%d", g_Ow5StageNames[TaRouteStageToIndex(hdr->route, i)],
                            hdr->score, hdr->lastDigit);
                    }
                    pos.y = (float)(pos.y + 18.0);
                }
            } else {
                RibStageHeader *stage = slots[selectedSlot]->GetStage(hdr->route, 0);
                g_AsciiInf->color.value = 0xffffff00u;
                if (stage == 0) {
                    g_AsciiInf->CreateTextF(&pos, "%s  ---------", g_Ow5StageNames[TaRouteStageToIndex(hdr->route, 0)]);
                } else if (slots[selectedSlot]->GetStage(hdr->route, 0) != 0) {
                    g_AsciiInf->CreateTextF(&pos, "%s  %8d%d", g_Ow5StageNames[16], hdr->score, hdr->lastDigit);
                }
            }
        }
        g_AsciiInf->color.value = 0xffffffffu;
        g_AsciiInf->alternateMode = 0;
        return 1;
    }
    }
    return 1;
}

} // namespace th128
