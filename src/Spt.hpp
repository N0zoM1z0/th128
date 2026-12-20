#pragma once

#include "EclVmRun.hpp"

class SptResourceInf;

// One node of the SptInf data list.
struct SptNode
{
    void *data;
    SptNode *next;
};

// RTTI SptInf, vtable 0x004A26E8: five virtual defaults, then the virtual
// destructor. Slot names are by index until their meaning is reviewed.
class SptInf
{
public:
    SptInf() {
        for (int i = 0; i < 8; ++i)
            mainContext.interps[i].duration = 0;
    }

    virtual int Slot00();
    virtual int Slot01(int argument);
    virtual int Slot02(int argument);
    virtual float Slot03(int argument);
    virtual int Slot04(int argument);
    virtual ~SptInf();

    th128::EclRunContext *activeContext;  // +0x0004
    th128::EclRunContext mainContext;     // +0x0008
    SptResourceInf *resource;           // +0x11AC
    th128::EclRunContext *mainNodeContext;
    SptNode *dataList;                   // +0x11B4
    SptNode *mainNodePrev;
};
static_assert(sizeof(SptInf) == 0x11BC, "actor script base");
static_assert(offsetof(SptInf, dataList) == 0x11B4, "script list next");
