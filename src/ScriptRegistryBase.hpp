#pragma once

// Base script-file registry (RTTI SptResourceInf, vtable 0x004A26DC); the
// enemy manager's EmSub1098B is the derived registry (vtable 0x004A2720).
struct SptRegistryBase
{
    void *vtbl;                                 // +0x00
    unsigned char unknown004[0x1090 - 0x04];
    int field1090;                              // +0x1090
    int field1094;                              // +0x1094

    SptRegistryBase();                          // 0x004146A0
};

extern void *g_SptRegistryBaseVtbl;             // 0x004A26DC
