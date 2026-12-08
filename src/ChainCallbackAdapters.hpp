#pragma once

// Registered chain callbacks whose registrars or bodies are still unmapped.
// Each forwards to the owner function named next to it.
int __fastcall CbdCb444c90(void *arg);                 // 0x00444C90
namespace th128 {
int __fastcall SoundTestPanelDraw(void *panel);        // 0x00444000
int __fastcall ScoreRecordListDraw(void *list);        // 0x00444510
int __fastcall TitleMode11Draw(void *title);           // 0x0044B670

// Empty out-of-line bodies kept by /OPT:NOREF; none has a caller.
void EmptyHook434BA0();
void EmptyHook434BB0();
void EmptyHook435020();
void EmptyHook43A0A0();
void EmptyHook43B670();
void EmptyHook43E420();
void EmptyHook4427A0();
void EmptyHook443390();
void EmptyHook443910();
}
