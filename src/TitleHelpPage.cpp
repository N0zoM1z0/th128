#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "HelpInf.hpp"
#include "OpusWave01.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;

namespace {
// Help-page view of the TitleInf owner, used at 0x0044E890.
struct HelpPageTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    unsigned char unknown028[0x28C];
    ZunTimer timer;
    unsigned char unknown2C8[0x1AC];
    AnmId helpHeader;
};

typedef char HelpPageTimer[(offsetof(HelpPageTitle, timer) == 0x2B4) ? 1 : -1];
typedef char HelpPageHeader[(offsetof(HelpPageTitle, helpHeader) == 0x474) ? 1 : -1];

__forceinline void ResetHelpPageTimer(ZunTimer &timer)
{
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

// 0x0044E890: title mode 16 opens the in-game help viewer and returns to the
// main menu once the viewer requests an exit.
int UpdateTitleMode16(TitleFrameView *owner)
{
    HelpPageTitle *title = reinterpret_cast<HelpPageTitle *>(owner);
    switch (title->step)
    {
    case 0:
    {
        HelpInf::Create();
        AnmId header = title->menuAnm->CreateVmByScript(107, NULL, 23, 0);
        title->helpHeader = header;
        title->step = 1;
        ResetHelpPageTimer(title->timer);
        g_HelpInf->originX = 128.0f;
        break;
    }
    case 1:
        if (g_HelpInf->exitRequested != 0)
        {
            g_AnmManager->StopVmById(title->helpHeader, 1);
            title->helpHeader.id = 0;
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
            HelpInf *help = g_HelpInf;
            if (help != 0)
            {
                help->Shutdown();
                delete help;
            }
        }
        break;
    }
    return 0;
}
} // namespace th128
