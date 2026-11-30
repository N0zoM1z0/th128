#pragma once
#include "Input.hpp"
#include "Supervisor.hpp"

namespace th128 {
struct JoystickDevice;
struct JoystickDeviceTable {
    void *methods0[7];
    HRESULT (__stdcall *Acquire)(JoystickDevice *self);
    void *method8;
    HRESULT (__stdcall *GetDeviceState)(JoystickDevice *self, DWORD size, void *state);
    void *methods10[15];
    HRESULT (__stdcall *Poll)(JoystickDevice *self);
};
struct JoystickDevice {
    JoystickDeviceTable *vtbl;
};
extern JoystickDevice *g_JoystickDevice;
extern short g_JoystickThresholdX, g_JoystickThresholdY;
unsigned int __fastcall MergeJoystickInput(unsigned int buttons);
}
