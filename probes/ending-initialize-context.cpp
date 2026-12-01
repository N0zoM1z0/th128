#include "../src/EndingInitialization.hpp"
#include "../src/GameErrorContext.hpp"
extern "C" int __stdcall EndingInitializeProbe(th128::EndingOwner *owner,
    ChainElem *element, int priority, const char *message) {
    int result = th128::InitializeEndingOwner(owner);
    result += th128::EndingCalcCallback(owner);
    result += g_Chain->RegisterCalc(element, priority);
    result += g_Chain->RegisterDraw(element, priority);
    g_GameErrorContext.Log(message, priority);
    return result;
}
