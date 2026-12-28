#include "GameWindowState.hpp"

#include <windows.h>

// Provisional names; the addresses are TH128 globals reviewed in the unit.
extern unsigned int g_GameFlags;        // bit 7 requests quit, bit 8 cleared with it
extern int g_CursorAlwaysVisible;

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_ACTIVATEAPP:
        g_GameWindow.activeParam = wParam;
        g_GameWindow.inactive = wParam == 0;
        break;
    case WM_SIZE:
        if (g_GameWindow.flags & 1)
        {
            switch (wParam)
            {
            case SIZE_MAXIMIZED:
                g_GameWindow.flags = (g_GameWindow.flags & ~0xC) | 2;
                break;
            }
        }
        break;
    case WM_CLOSE:
        g_GameFlags = (g_GameFlags & ~0x100) | 0x80;
        return 1;
    case WM_ERASEBKGND:
        return 1;
    case WM_SETCURSOR:
        if (!g_CursorAlwaysVisible)
        {
            if (g_GameWindow.inactive)
            {
                SetCursor(LoadCursorA(NULL, IDC_ARROW));
                while (ShowCursor(TRUE) < 0)
                {
                }
            }
            else
            {
                while (ShowCursor(FALSE) >= 0)
                {
                }
                SetCursor(NULL);
            }
        }
        else
        {
            SetCursor(LoadCursorA(NULL, IDC_ARROW));
            ShowCursor(TRUE);
        }
        return 1;
    case WM_SYSCOMMAND:
        switch (wParam & 0xFFF0)
        {
        case SC_MOUSEMENU:
        case SC_KEYMENU:
            return 1;
        }
        break;
    case WM_LBUTTONDOWN:
        SetForegroundWindow(window);
        break;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}
