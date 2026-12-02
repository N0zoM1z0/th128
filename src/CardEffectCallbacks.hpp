#pragma once
namespace th128 {
// Provisional callable view of the manager at 0x0040EAA0; no layout is asserted.
struct CardEffectCalcView {
    int Update();
};
int __fastcall CardEffectCalcCallback(void *context);
int __fastcall CardEffectDrawCallback(void *context);
}
