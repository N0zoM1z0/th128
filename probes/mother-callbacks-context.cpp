#include "../src/MotherCallbacks.hpp"
#include "../src/CleanBatchC.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
Chain *g_Chain = 0;
int g_ThreadFlag4B4D8C = 0;

extern "C" int __stdcall MotherCallbacksProbe(th128::MotherDrawState *a, th128::MotherDrawState *b, CbcPauseObj *c, CbcPauseObj *d,
    const ZunVec3 *position, int script, int state, unsigned int flags) {
    int result = a->Draw() + b->Draw() + c->Close() + d->Close();
    g_Chain->CreateAndRegisterCalc(th128::Ow23MotherCalc, c, 3);
    g_Chain->CreateAndRegisterDraw(th128::Ow23MotherDraw, a, 60);
    result += a->resource->CreateVmByScript(script, position, state, flags).id;
    return result;
}
