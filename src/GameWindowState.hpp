#ifndef TH128_GAME_WINDOW_STATE_HPP
#define TH128_GAME_WINDOW_STATE_HPP

#include <stddef.h>
#include <windows.h>

// The game window object at 0x004D3970. The original clears it as one block of
// 0x20AC bytes, and passes the addresses of its members to
// SystemParametersInfoA (0x004545D0). Member names are provisional; members
// that no maintained source uses yet stay as padding.
struct GameWindowState
{
    HWND window;                    // +0x0000 (0x004D3970)
    int quit;                       // +0x0004
    HINSTANCE instance;             // +0x0008
    WPARAM activeParam;             // +0x000C
    int inactive;                   // +0x0010
    unsigned char pad0014[0x15];
    char appDataPath[0x1000];       // +0x0029 (0x004D3999)
    char modulePath[0x1000];        // +0x1029 (0x004D4999)
    int savedScreenSave;            // +0x202C (0x004D599C)
    int savedLowPower;              // +0x2030
    int savedPowerOff;              // +0x2034
    unsigned int flags;             // +0x2038 (0x004D59A8)
    unsigned char pad203C[0x3C];
    int inputMode;                  // +0x2078 (0x004D59E8), selects a triple at +0x207C
    unsigned char pad207C[0x30];
};

static_assert(offsetof(GameWindowState, savedScreenSave) == 0x202C, "saved screen saver flag");
static_assert(offsetof(GameWindowState, inputMode) == 0x2078, "input mode");
static_assert(sizeof(GameWindowState) == 0x20AC, "window object size");

extern GameWindowState g_GameWindow;    // 0x004D3970

#endif
