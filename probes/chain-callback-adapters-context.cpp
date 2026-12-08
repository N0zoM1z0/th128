// The registrars publish these adapters to the chain; the empty bodies stay out of line.
#include "../src/ChainCallbackAdapters.hpp"
typedef int (__fastcall *ChainCallback)(void *);
ChainCallback g_AdapterCallbacks[] = {
    &CbdCb444c90, &th128::SoundTestPanelDraw, &th128::ScoreRecordListDraw, &th128::TitleMode11Draw
};
typedef void (*EmptyHook)();
EmptyHook g_EmptyHooks[] = {
    &th128::EmptyHook434BA0, &th128::EmptyHook434BB0, &th128::EmptyHook435020,
    &th128::EmptyHook43A0A0, &th128::EmptyHook43B670, &th128::EmptyHook43E420,
    &th128::EmptyHook4427A0, &th128::EmptyHook443390, &th128::EmptyHook443910
};
extern "C" int __stdcall ChainAdaptersProbe(void *arg, int index)
{
    g_EmptyHooks[(unsigned int)index % 9]();
    return g_AdapterCallbacks[(unsigned int)index % 4](arg);
}
