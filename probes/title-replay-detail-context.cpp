#include "TitleReplayDetail.hpp"

extern "C" int __stdcall TitleReplayDetailProbe(th128::TitleReplayDetail *title)
{
    return title->Draw();
}
