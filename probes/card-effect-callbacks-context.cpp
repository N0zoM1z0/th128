#include "../src/CardEffectCallbacks.hpp"
typedef int (__fastcall *CardEffectCallbackFunction)(void *);
extern "C" void __stdcall CardEffectCallbacksProbe(CardEffectCallbackFunction *callbacks)
{
    callbacks[0] = &th128::CardEffectCalcCallback;
    callbacks[1] = &th128::CardEffectDrawCallback;
}
