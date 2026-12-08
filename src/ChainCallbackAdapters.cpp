#include "ChainCallbackAdapters.hpp"

namespace th128 {
struct ScoreRecordView
{
    int Update();                                      // 0x004446D0
};
int __stdcall DrawSoundTestPanel(void *panel);         // 0x00443CB0
void DrawScoreRecordList();                            // 0x00444520
void DrawTitleMode11();                                // 0x0044B3E0
}

using namespace th128;

int __fastcall CbdCb444c90(void *arg)
{
    return static_cast<ScoreRecordView *>(arg)->Update();
}

namespace th128 {
int __fastcall SoundTestPanelDraw(void *panel)
{
    return DrawSoundTestPanel(panel);
}

int __fastcall ScoreRecordListDraw(void *)
{
    DrawScoreRecordList();
    return 0;
}

int __fastcall TitleMode11Draw(void *)
{
    DrawTitleMode11();
    return 0;
}

void EmptyHook434BA0() {}
void EmptyHook434BB0() {}
void EmptyHook435020() {}
void EmptyHook43A0A0() {}
void EmptyHook43B670() {}
void EmptyHook43E420() {}
void EmptyHook4427A0() {}
void EmptyHook443390() {}
void EmptyHook443910() {}
}
