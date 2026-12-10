#include "TitleChildVm.hpp"

namespace th128 {
int __stdcall RefreshTitleRouteDisplay(TitleMenuChildVms *menu);
}

extern "C" int __stdcall TitleRouteMenuProbe(th128::TitleMenuChildVms *menu)
{
    return th128::RefreshTitleRouteDisplay(menu);
}
