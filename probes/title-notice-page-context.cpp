// The page is reached from TitleFrameView::Update; the probe supplies a caller.
// The extra calls keep the shared helpers' full argument lists, as in the game.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"
#include "../src/OpusWave08.hpp"

namespace th128 {
struct TitleFrameView;
int __stdcall UpdateTitleNoticePage(TitleFrameView *title);
}

extern "C" int __stdcall TitleNoticeProbe(th128::TitleFrameView *title,
    AnmResource *resource, const ZunVec3 *position, int script, const char *name)
{
    resource->CreateVmByScript(script, position, script, (unsigned int)script);
    th128::Ow8PlayBgmFile(script, name);
    th128::Ow8BgmPlayHeard(script, script);
    return th128::UpdateTitleNoticePage(title);
}
