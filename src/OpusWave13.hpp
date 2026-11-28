#pragma once

#include "AnmManager.hpp"
#include "AnmVm.hpp"

namespace th128 {

// ---- StopVmById wrappers ----
void __stdcall Ow13StopInterrupt1(AnmId *id); // 0x00407EB0
void __stdcall Ow13StopInterrupt2(AnmId *id); // 0x004141C0
void __stdcall Ow13StopInterrupt3(AnmId *id); // 0x004141D0
void __stdcall Ow13StopInterrupt8(AnmId *id); // 0x00425A60
void __stdcall Ow13StopInterrupt6(AnmId *id); // 0x00439E80

struct Ow13Gui {
    unsigned char pad0000[0x5888];
    AnmId primaryLabel; // +0x5888
};
extern Ow13Gui *g_Ow13Gui; // 0x004B8950
void Ow13StopGuiPrimaryLabel(); // 0x00425C90

struct Ow13AsciiInf {
    unsigned char pad00000[0x1C89C];
    AnmId pauseVm; // +0x1C89C
};
extern Ow13AsciiInf *g_Ow13AsciiInf; // 0x004B8920
void Ow13StopAsciiPauseVm(); // 0x00414170

// ---- GetVmById liveness checks ----
struct Ow13IdAt6C {
    unsigned char pad00[0x6C];
    AnmId vm; // +0x6C
};
int Ow13IsVmAlive6C(Ow13IdAt6C *owner); // 0x0043A3A0
int Ow13IsVmAlive(AnmId *id);           // 0x00410DA0
struct Ow13IdAt12A8 {
    unsigned char pad0000[0x12A8];
    AnmId vm; // +0x12A8
};
void Ow13ResolveVm12A8(Ow13IdAt12A8 *owner); // 0x00414B30

// ---- 0x00467A30: set a VM's +0x2C scale by id ----
void __stdcall Ow13SetVmScaleById(AnmId *id, float scale);

} // namespace th128
