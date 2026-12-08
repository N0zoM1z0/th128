// The sound-test menu registers its calculation member with the chain.
#include "../src/SoundTestMenu.hpp"
#include "../src/ZunTimer.hpp"
// Any live timer reset publishes &g_TimeScale, as the rest of the game does.
typedef int (th128::SoundTestMenu::*SoundTestCallback)();
SoundTestCallback g_SoundTestCallbacks[] = { &th128::SoundTestMenu::OnTick };
typedef int (th128::SoundTestPanel::*SoundPanelCallback)();
SoundPanelCallback g_SoundPanelCallbacks[] = { &th128::SoundTestPanel::OnTick };
extern "C" int __stdcall SoundTestMenuProbe(th128::SoundTestMenu *menu, MenuCursor *cursor, int delta, int index)
{
    cursor->Move(delta);
    reinterpret_cast<ZunTimer *>(cursor)->Reset();
    th128::SoundTestPanel *panel = reinterpret_cast<th128::SoundTestPanel *>(cursor);
    return (menu->*g_SoundTestCallbacks[(unsigned int)index % 1])() + (panel->*g_SoundPanelCallbacks[(unsigned int)delta % 1])();
}
