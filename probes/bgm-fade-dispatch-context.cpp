#include "../src/BgmFadeDispatch.hpp"

extern "C" void __stdcall BgmFadeDispatchProbe() {
    th128::UpdateBgmFade();
    th128::UpdateBgmFade();
}
