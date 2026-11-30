#include "TitleShutdown.hpp"
#include "MotherExit.hpp"
#include "LifecycleWaveB.hpp"
#include <string.h>

namespace th128 {

TitleInf *g_TitleInf = NULL;

TitleInf::TitleInf() {
    memset(this, 0, sizeof(*this));
    flags |= 2u;
    g_TitleInf = this;
}

TitleInf *TitleInf::Create() {
    TitleInf *title = new TitleInf;
    g_MotherExitMode = 0;
    title->thread.Start(reinterpret_cast<ThreadStartRoutine>(LwbTitleBootWait), title);
    return title;
}

} // namespace th128
