#ifndef TH128_GAME_WINDOW_STATE_HPP
#define TH128_GAME_WINDOW_STATE_HPP

#include <stddef.h>
#include <windows.h>

// The game window object at 0x004D3970. The original clears it as one block of
// 0x20AC bytes, and passes the addresses of its members to
// SystemParametersInfoA (0x004545D0). Member names are provisional; members
// that no maintained source uses yet stay as padding.
#pragma pack(push, 4)
struct GameWindowModeBits
{
    unsigned int initialized : 1;
    unsigned int pendingModeChange : 1;
    unsigned int mode : 2;
    unsigned int refreshFlag : 1;
    unsigned int otherFlags : 27;
};

struct GameWindowState
{
    HWND window;                    // +0x0000 (0x004D3970)
    int quit;                       // +0x0004
    HINSTANCE instance;             // +0x0008
    WPARAM activeParam;             // +0x000C
    int inactive;                   // +0x0010
    unsigned char pad0014[4];
    LARGE_INTEGER clockFrequency;  // +0x0018
    LARGE_INTEGER clockStart;      // +0x0020
    unsigned char pad0028[1];
    char appDataPath[0x1000];       // +0x0029 (0x004D3999)
    char modulePath[0x1000];        // +0x1029 (0x004D4999)
    int savedScreenSave;            // +0x202C (0x004D599C)
    int savedLowPower;              // +0x2030
    int savedPowerOff;              // +0x2034
    union {                         // +0x2038 (0x004D59A8)
        unsigned int flags;
        GameWindowModeBits modeBits;
    };
    int modeCooldown;               // +0x203C
    double frameTime;               // +0x2040
    double previousFrameTime;       // +0x2048
    double nextFrameTime;           // +0x2050
    double timeOrigin;              // +0x2058
    double lastPresentTime;         // +0x2060
    double lastRasterTime;          // +0x2068
    unsigned char pad2070[8];
    int inputMode;                  // +0x2078 (0x004D59E8), selects a triple at +0x207C
    int modeValues[4][3];           // +0x207C

    void InitSystemPathsAndDwm();
};

#pragma pack(pop)

static_assert(offsetof(GameWindowState, clockFrequency) == 0x0018, "performance clock frequency");
static_assert(offsetof(GameWindowState, savedScreenSave) == 0x202C, "saved screen saver flag");
static_assert(offsetof(GameWindowState, flags) == 0x2038, "window flags");
static_assert(offsetof(GameWindowState, timeOrigin) == 0x2058, "frame clock origin");
static_assert(offsetof(GameWindowState, inputMode) == 0x2078, "input mode");
static_assert(sizeof(GameWindowState) == 0x20AC, "window object size");

extern GameWindowState g_GameWindow;    // 0x004D3970

#endif
