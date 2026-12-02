#include "CardEffectCallbacks.hpp"
#include "AsciiScreenDraw.hpp"
namespace th128 {
int __fastcall CardEffectCalcCallback(void *context)
{
    return static_cast<CardEffectCalcView *>(context)->Update();
}
int __fastcall CardEffectDrawCallback(void *context)
{
    return AsDrawFreezeHud(static_cast<AsFreezeHud *>(context));
}
}
