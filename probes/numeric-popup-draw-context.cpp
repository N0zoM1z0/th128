// The draw chain calls the panel drawing through its registered adapter.
#include "../src/ChainCallbackAdapters.hpp"

extern "C" int __stdcall NumericPopupDrawProbe(void *panel)
{
    return th128::SoundTestPanelDraw(panel);
}
