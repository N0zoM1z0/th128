// The sound-test menu registers its calculation member with the chain.
#include "../src/SoundTestMenu.hpp"
typedef int (th128::SoundTestMenu::*SoundTestCallback)();
SoundTestCallback g_SoundTestCallbacks[] = { &th128::SoundTestMenu::OnTick };
extern "C" int __stdcall SoundTestMenuProbe(th128::SoundTestMenu *menu, MenuCursor *cursor, int delta, int index)
{
    cursor->Move(delta);
    return (menu->*g_SoundTestCallbacks[(unsigned int)index % 1])();
}
