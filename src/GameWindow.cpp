#include "GameWindowState.hpp"

#include <windows.h>
#include <string.h>

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

extern unsigned char g_ConfigWindowMode;    // 0x004D304D
extern unsigned char g_ConfigFlag304E;      // 0x004D304E
extern unsigned char g_ConfigFrameSkip;     // 0x004D3053
extern int g_ConfigWindowX;                 // 0x004D3058
extern int g_ConfigWindowY;                 // 0x004D305C
extern int g_CursorAlwaysVisible;
extern RECT g_MainWindowRect;               // 0x004D2E78
extern HWND g_DeviceWindow;                 // 0x004D2EC0

int __stdcall CreateGameWindow(HINSTANCE instance)
{
    WNDCLASSA windowClass;
    ZeroMemory(&windowClass, sizeof(windowClass));
    windowClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    windowClass.hCursor = LoadCursorA(NULL, IDC_ARROW);
    windowClass.hInstance = instance;
    windowClass.lpfnWndProc = WindowProc;
    g_GameWindow.activeParam = 1;
    g_GameWindow.inactive = 0;
    windowClass.lpszClassName = "BASE";
    RegisterClassA(&windowClass);

    g_GameWindow.modeBits.mode = g_ConfigWindowMode;
    g_CursorAlwaysVisible = g_GameWindow.modeBits.mode != 0;
    if (g_ConfigFlag304E == 0 && g_ConfigFrameSkip == 2)
    {
        g_GameWindow.modeBits.refreshFlag = 1;
    }
    else
    {
        g_GameWindow.modeBits.refreshFlag = 0;
    }
    g_GameWindow.modeValues[0][0] = 15;
    g_GameWindow.modeValues[0][1] = 15;
    g_GameWindow.modeValues[0][2] = 0;
    g_GameWindow.modeValues[1][0] = 12;
    g_GameWindow.modeValues[1][1] = 12;
    g_GameWindow.modeValues[1][2] = 0;
    g_GameWindow.modeValues[2][0] = 12;
    g_GameWindow.modeValues[2][1] = 12;
    g_GameWindow.modeValues[2][2] = 0;
    g_GameWindow.modeValues[3][0] = 8;
    g_GameWindow.modeValues[3][1] = 8;
    g_GameWindow.modeValues[3][2] = 0;
    g_GameWindow.inputMode = 0;

    HWND window;
    if (!g_CursorAlwaysVisible)
    {
        window = CreateWindowExA(0, "BASE", "\x97" "d\x90\xb8\x91\xe5\x90\xed\x91\x88\x81@\x81` \x93\x8c\x95\xfb\x8eO\x8c\x8e\x90\xb8. ver 1.00a", WS_POPUP | WS_VISIBLE,
                                 0, 0, 640, 480, NULL, NULL, instance, NULL);
    }
    else
    {
        int width;
        int height;
        if (g_GameWindow.modeBits.mode == 3)
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 1280;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 960;
        }
        else if (g_GameWindow.modeBits.mode == 2)
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 960;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 720;
        }
        else
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 480;
        }
        const int outerHeight = height + GetSystemMetrics(SM_CYCAPTION);
        window = CreateWindowExA(0, "BASE", "\x97" "d\x90\xb8\x91\xe5\x90\xed\x91\x88\x81@\x81` \x93\x8c\x95\xfb\x8eO\x8c\x8e\x90\xb8. ver 1.00a",
                                 WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX,
                                 g_ConfigWindowX, g_ConfigWindowY, width, outerHeight,
                                 NULL, NULL, instance, NULL);
    }
    g_GameWindow.window = window;
    GetWindowRect(window, &g_MainWindowRect);
    g_DeviceWindow = g_GameWindow.window;
    if (g_GameWindow.window == NULL)
    {
        return 1;
    }
    SendMessageA(g_GameWindow.window, WM_SYSCOMMAND, SC_MINIMIZE, 0);
    Sleep(16);
    SendMessageA(g_GameWindow.window, WM_SYSCOMMAND, SC_RESTORE, 0);
    return 0;
}
