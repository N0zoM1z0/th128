#include "JoystickMerge.hpp"
#include "DebugLog.hpp"
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <mmsystem.h>
#include <string.h>

namespace th128 {

unsigned int __fastcall MergeJoystickInput(unsigned int buttons) {
    JOYINFOEX info;
    DIJOYSTATE2 state;
    if ((g_Supervisor.flags & 0x800) == 0) {
        memset(&info, 0, sizeof(info));
        info.dwSize = sizeof(info);
        info.dwFlags = 0xff;
        if (joyGetPosEx(0, &info) != 0)
            return buttons;
        if (g_InputStates[0].padButtons[0] >= 0)
            buttons |= (info.dwButtons & (1u << g_InputStates[0].padButtons[0])) ? 1 : 0;
        if (g_InputStates[0].padButtons[1] >= 0)
            buttons |= (info.dwButtons & (1u << g_InputStates[0].padButtons[1])) ? 2 : 0;
        if (g_InputStates[0].padButtons[4] >= 0)
            buttons |= (info.dwButtons & (1u << g_InputStates[0].padButtons[4])) ? 0x100 : 0;
        if (g_InputStates[0].padButtons[3] >= 0)
            buttons |= (info.dwButtons & (1u << g_InputStates[0].padButtons[3])) ? 8 : 0;
        if (g_InputStates[0].padButtons[2] >= 0)
            buttons |= (info.dwButtons & (1u << g_InputStates[0].padButtons[2])) ? 0x200 : 0;
        const unsigned int bandX = (g_JoyCaps.wXmax - g_JoyCaps.wXmin) >> 2;
        const unsigned int midX = (g_JoyCaps.wXmin + g_JoyCaps.wXmax) >> 1;
        buttons |= (info.dwXpos > midX + bandX ? 0x80 : 0) |
                   (info.dwXpos < midX - bandX ? 0x40 : 0);
        const unsigned int bandY = (g_JoyCaps.wYmax - g_JoyCaps.wYmin) >> 2;
        const unsigned int midY = (g_JoyCaps.wYmin + g_JoyCaps.wYmax) >> 1;
        buttons |= (info.dwYpos > midY + bandY ? 0x20 : 0) |
                   (info.dwYpos < midY - bandY ? 0x10 : 0);
        return buttons;
    }

    if (FAILED(g_JoystickDevice->vtbl->Poll(g_JoystickDevice))) {
        int attempts = 0;
        HRESULT result = g_JoystickDevice->vtbl->Acquire(g_JoystickDevice);
        while (result == (HRESULT)0x8007001e) {
            result = g_JoystickDevice->vtbl->Acquire(g_JoystickDevice);
            DebugPrint("error : DIERR_INPUTLOST %d\r\n", attempts);
            if (++attempts >= 400)
                return buttons;
        }
        return buttons;
    }

    memset(&state, 0, sizeof(state));
    if (FAILED(g_JoystickDevice->vtbl->GetDeviceState(g_JoystickDevice, sizeof(state), &state)))
        return buttons;
    if (g_InputStates[0].padButtons[0] >= 0)
        buttons |= state.rgbButtons[g_InputStates[0].padButtons[0]] >> 7;
    if (g_InputStates[0].padButtons[1] >= 0)
        buttons |= (state.rgbButtons[g_InputStates[0].padButtons[1]] >> 6) & 2;
    if (g_InputStates[0].padButtons[4] >= 0)
        buttons |= (state.rgbButtons[g_InputStates[0].padButtons[4]] & 0x80) << 1;
    if (g_InputStates[0].padButtons[3] >= 0)
        buttons |= (state.rgbButtons[g_InputStates[0].padButtons[3]] >> 4) & 8;
    if (g_InputStates[0].padButtons[2] >= 0)
        buttons |= (state.rgbButtons[g_InputStates[0].padButtons[2]] & 0x80) << 2;
    buttons |= state.lX < -static_cast<int>(g_JoystickThresholdX) ? 0x40 : 0;
    buttons |= state.lY < -static_cast<int>(g_JoystickThresholdY) ? 0x10 : 0;
    buttons |= state.lX > g_JoystickThresholdX ? 0x80 : 0;
    buttons |= state.lY > g_JoystickThresholdY ? 0x20 : 0;
    return buttons;
}

} // namespace th128
