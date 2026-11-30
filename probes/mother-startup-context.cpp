#include "../src/OpusWave23.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
Chain *g_Chain = 0;
int g_ThreadFlag4B4D8C = 0;

extern "C" int __stdcall MotherStartupProbe(th128::Ow23Mother *a, th128::Ow23Mother *b, ThreadStartRoutine start) {
    int result = th128::Ow23MotherInit(a);
    result += th128::Ow23MotherInit(b);
    a->thread.Start(start, b);
    return result;
}
