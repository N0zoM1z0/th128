#include "OpusWave13.hpp"

namespace th128 {

void __stdcall Ow13StopInterrupt1(AnmId *id) {
    g_AnmManager->StopVmById(*id, 1);
}

void __stdcall Ow13StopInterrupt2(AnmId *id) {
    g_AnmManager->StopVmById(*id, 2);
}

void __stdcall Ow13StopInterrupt3(AnmId *id) {
    g_AnmManager->StopVmById(*id, 3);
}

void __stdcall Ow13StopInterrupt8(AnmId *id) {
    g_AnmManager->StopVmById(*id, 8);
}

void __stdcall Ow13StopInterrupt6(AnmId *id) {
    g_AnmManager->StopVmById(*id, 6);
}

void Ow13StopGuiPrimaryLabel() {
    g_AnmManager->StopVmById(g_Ow13Gui->primaryLabel, 1);
}

void Ow13StopAsciiPauseVm() {
    Ow13AsciiInf *ascii = g_Ow13AsciiInf;
    g_AnmManager->StopVmById(ascii->pauseVm, 1);
    ascii->pauseVm.id = 0;
}

int Ow13IsVmAlive6C(Ow13IdAt6C *owner) {
    AnmVm *vm = g_AnmManager->GetVmById(owner->vm);
    if (vm == 0) {
        owner->vm.id = 0;
    }
    return vm != 0;
}

int Ow13IsVmAlive(AnmId *id) {
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm == 0) {
        id->id = 0;
    }
    return vm != 0;
}

void Ow13ResolveVm12A8(Ow13IdAt12A8 *owner) {
    AnmVm *vm = g_AnmManager->GetVmById(owner->vm);
    if (vm == 0) {
        owner->vm.id = 0;
    }
}

void __stdcall Ow13SetVmScaleById(AnmId *id, float scale) {
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm != 0) {
        vm->flags |= 4;
        *(float *)((char *)vm + 0x2C) = scale;
    }
}

} // namespace th128
