// The SDK prototype omits dllimport. Suppress that declaration here so
// WinMain calls the import slot, as the target does.
#define Direct3DCreate9 Direct3DCreate9SdkPrototype
#include <d3d9.h>
#undef Direct3DCreate9
extern "C" __declspec(dllimport) IDirect3D9 *WINAPI Direct3DCreate9(UINT sdkVersion);

#include "AppDevice.hpp"
#include "AppImageChecksum.hpp"
#include "AnmManager.hpp"
#include "AnmManagerCtor.hpp"
#include "Chain.hpp"
#include "EhBatchF.hpp"
#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "Input.hpp"
#include "LzssStreamHelpers.hpp"
#include "MotherPauseWave.hpp"
#include "SoundAnmHelpers.hpp"
#include "SoundMgrWave.hpp"
#include "StartupShortcut.hpp"
#include "Supervisor.hpp"
#include "SupervisorDevice.hpp"
#include "SupervisorFrame.hpp"
#include "SupervisorRenderState.hpp"
#include "SupervisorSurfaces.hpp"
#include "Win32SysWave.hpp"
#include "ZeroCallMedium2.hpp"

#include <mmsystem.h>
#include <new>
#include <string.h>

extern unsigned int g_WindowFlags;     // 0x004D59A8
extern IDirect3D9 *g_SupervisorD3D9;    // 0x004D2E6C
extern double g_TimeOrigin;             // 0x004D59C8

double __cdecl GetElapsedSeconds();
int __stdcall CreateGameWindow(HINSTANCE instance);
void __stdcall FlushGameErrorLog(const char *path);
void SpReleaseAllSurfaces();
extern "C" __declspec(dllimport) BOOL WINAPI WINNLSEnableIME(HWND window, BOOL enabled);

namespace th128 {
struct ChainShutdownView;
ChainShutdownView *__stdcall DeleteChain(ChainShutdownView *owner);

void InitializeAppInput();              // 0x00456620
void SoundStartupThread();              // 0x004576E0; plain RET

extern ThreadInf g_AppStartupThread;    // 0x004B4EF4
extern LsZero0Twice *g_AppStartupAllocation; // 0x004D2E10
extern HINSTANCE g_AppInstance;         // 0x004D3978
extern HINSTANCE g_RenderInstance;      // 0x004D2E68
extern int g_AppQuit;                   // 0x004D3974
extern int g_WindowModeCooldown;        // 0x004D59AC
extern unsigned int g_ViewportDirty;    // 0x004D33DC
extern double g_AppFrameTime;           // 0x004D59B0
extern double g_AppPreviousFrameTime;   // 0x004D59B8
extern double g_AppNextFrameTime;       // 0x004D59C0
extern double g_AppLastPresentTime;     // 0x004D59D0
extern double g_AppLastRasterTime;      // 0x004D59D8
}

namespace {
struct AppPresentationState {
    D3DPRESENT_PARAMETERS active;
    D3DPRESENT_PARAMETERS windowed;
};
typedef char AppPresentationStrideCheck[sizeof(D3DPRESENT_PARAMETERS) == 0x38 ? 1 : -1];
typedef char AppSoundManagerSizeCheck[sizeof(th128::SaSoundMgr) == 0x5460 ? 1 : -1];

inline AppPresentationState &Presentation()
{
    return *reinterpret_cast<AppPresentationState *>(&g_Supervisor.backBufferWidth);
}

inline SupervisorSurfaceState &Surfaces()
{
    return *reinterpret_cast<SupervisorSurfaceState *>(&th128::g_RenderInstance);
}
}

extern "C" int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    using namespace th128;
    int result = 0;
    bool configured = false;
    MSG msg;
    BYTE keys[256];
    char path[0x1000];

    g_AppInstance = instance;
    timeBeginPeriod(1);
    LsZero0Twice *startup = new LsZero0Twice;
    if (startup != 0) {
        startup->v = 0;
        startup->v = 0;
    } else {
        startup = NULL;
    }
    g_Supervisor.flags |= 0x8000;
    g_AppStartupAllocation = startup;
    {
        CRITICAL_SECTION *section = g_Supervisor.criticalSections;
        int remaining = sizeof(g_Supervisor.criticalSections) / sizeof(*section);
        do {
            InitializeCriticalSection(section++);
        } while (--remaining != 0);
    }
    g_GameErrorContext.Log("\x93\x8c\x95\xfb\x93\xae\x8d\xec\x8bL\x98^ --------------------------------------------- \r\n");
    g_WswGlobal4db7e8 = reinterpret_cast<int>(CreateMutexA(0, TRUE, "Touhou 12 App"));
    do {
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            g_GameErrorContext.Fatal("\x93\xf1\x82\xc2\x82\xcd\x8bN\x93\xae\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
            break;
        }
        if (CheckStartupShortcut() == -1)
            break;
        g_RenderInstance = instance;
        g_WswSupervisor.InitSystemPathsAndDwm();
        if (g_MpwSupervisor.LoadConfig() != 0)
            break;
        GetKeyboardState(keys);
        if ((g_Zc2CfgFlags & 0x100) || (keys[VK_SHIFT] & 0x80)) {
            DialogBoxParamA(instance, MAKEINTRESOURCEA(203), 0, Zc2ConfigDialogProc, 0);
        }
        if (g_WindowFlags & 0x60)
            break;
        g_WindowFlags = (g_WindowFlags & ~0xCu) | ((g_MpwConfig.f1d << 2) & 0xCu);
        ReadAppImageChecksum();
        configured = true;
    } while (false);
    if (!configured)
        goto shutdown;

restart:
    {
        Chain *chain = new Chain;
        if (chain == NULL)
            chain = NULL;
        g_Chain = chain;
    }
    g_SupervisorD3D9 = Direct3DCreate9(D3D_SDK_VERSION);
    if (g_SupervisorD3D9 == 0) {
        g_GameErrorContext.Fatal("Direct3D \x83I\x83u\x83W\x83\x46\x83N\x83g\x82\xcd\x89\xbd\x8c\xcc\x82\xa9\x8d\xec\x90\xac\x8fo\x97\x88\x82\xc8\x82\xa9\x82\xc1\x82\xbd\r\n");
        goto shutdown;
    }
    if (CreateGameWindow(instance) != 0)
        goto shutdown;
    InitJoypad();
    ClearKeyboardState();
    InitializeAppInput();
    g_AppStartupThread.Stop();
    memset(&g_SaSoundMgr, 0, sizeof(g_SaSoundMgr));
    g_SaSoundArg = g_Supervisor.mainWindow;
    g_SaSoundThread = CreateThread(0, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(&SoundStartupThread),
                                  &g_SaSoundMgr, 0, &g_SaSoundThreadId);
    if (InitializeAppDevice() != 0)
        goto shutdown;
    {
        AmcAnmManager *manager = new AmcAnmManager;
        if (manager == NULL)
            manager = NULL;
        g_AnmManager = reinterpret_cast<AnmManager *>(manager);
    }
    if (!g_Supervisor.cursorAlwaysVisible) {
        WINNLSEnableIME(0, FALSE);
        while (ShowCursor(FALSE) >= 0) {}
        SetCursor(0);
    }
    g_TimeOrigin = 0.0;
    g_AppPreviousFrameTime = g_AppFrameTime = g_AppNextFrameTime = GetElapsedSeconds();
    g_AppLastPresentTime = g_AppLastRasterTime = GetElapsedSeconds();
    SetForegroundWindow(g_Supervisor.mainWindow);
    result = MpwRegisterSupervisorChains();
    if (result != 0) {
        if (result != -1)
            result = 2;
        goto shutdownFrame;
    }

    g_WindowFlags |= 1;
    result = 0;
    reinterpret_cast<SupervisorFrame *>(&g_Supervisor.mainWindow)->framesSinceDraw = -4;
    while (!g_AppQuit) {
        if (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
            continue;
        }

        HRESULT status = g_Supervisor.d3dDevice->TestCooperativeLevel();
        if (status == D3D_OK && !(g_WindowFlags & 2)) {
            SupervisorFrame *frame = reinterpret_cast<SupervisorFrame *>(&g_Supervisor.mainWindow);
            if (g_WindowFlags & 0x10)
                result = RunAdaptiveFrame(frame);
            else if (Presentation().active.PresentationInterval == D3DPRESENT_INTERVAL_ONE && !g_Supervisor.configFlag304E)
                result = RunVsyncFrame(frame);
            else
                result = RunTimedFrame(frame);
            if (result != 0)
                break;
            g_Supervisor.flags &= ~0x10u;
            continue;
        }
        if (status != D3D_OK && status != D3DERR_DEVICENOTRESET)
            continue;

        g_WindowModeCooldown = 10;
        if (g_WindowFlags & 2) {
            if (!(g_WindowFlags & 0xC)) {
                GetWindowRect(g_Supervisor.mainWindow, &g_Supervisor.mainWindowRect);
                Presentation().windowed = Presentation().active;
                Presentation().active.FullScreen_RefreshRateInHz = 60;
                Presentation().active.PresentationInterval = g_WindowFlags & 0x10 ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                Presentation().active.Windowed = FALSE;
                Presentation().active.BackBufferFormat = g_MpwConfig.f1a != 0 ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
            } else {
                Presentation().active.BackBufferFormat = g_AppDesktopMode.Format;
                Presentation().active.FullScreen_RefreshRateInHz = 0;
                if (g_WindowFlags & 0x10)
                    Presentation().active.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
                else
                    Presentation().active.PresentationInterval = g_AppDesktopMode.RefreshRate != 60 ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                Presentation().active.Windowed = TRUE;
            }
        }
        SpReleaseAllSurfaces();
        ReleaseAnmRenderTargets();
        status = g_Supervisor.d3dDevice->Reset(&Presentation().active);
        if (status != D3D_OK) {
            if (status == D3DERR_DEVICELOST) {
                WswLog("Reset error D3DERR_DEVICELOST\n", status);
                continue;
            } else if (status == D3DERR_DRIVERINTERNALERROR) {
                WswLog("Reset error D3DERR_DRIVERINTERNALERROR\n", status);
            } else if (status == D3DERR_INVALIDCALL) {
                WswLog("Reset error D3DERR_INVALIDCALL\n", status);
            } else if (status == D3DERR_OUTOFVIDEOMEMORY) {
                WswLog("Reset error D3DERR_OUTOFVIDEOMEMORY\n", status);
            } else if (status == E_OUTOFMEMORY) {
                WswLog("Reset error E_OUTOFMEMORY\n", status);
            }
            break;
        }

        InitializeSupervisorRenderState();
        RecreateAnmRenderTargets();
        g_Supervisor.flags |= 0x10;
        g_ViewportDirty = 3;
        if (g_WindowFlags & 2) {
            const unsigned int mode = (g_WindowFlags >> 2) & 3;
            if (mode) {
                int w, h;
                if (mode == 3) {
                    w = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 1280;
                    h = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 960;
                } else if (mode == 2) {
                    w = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 960;
                    h = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 720;
                } else {
                    w = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 640;
                    h = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 480;
                }
                h += GetSystemMetrics(SM_CYCAPTION);
                SetWindowLongA(g_Supervisor.mainWindow, GWL_STYLE, 0x10CB0000);
                SetWindowPos(g_Supervisor.mainWindow, 0, g_Supervisor.mainWindowRect.left,
                             g_Supervisor.mainWindowRect.top, w, h, SWP_SHOWWINDOW | SWP_FRAMECHANGED);
                ShowWindow(g_Supervisor.mainWindow, SW_SHOWNORMAL);
                WINNLSEnableIME(0, TRUE);
                while (ShowCursor(TRUE) < 0) {}
            } else {
                SetWindowLongA(g_Supervisor.mainWindow, GWL_STYLE, WS_VISIBLE | WS_POPUP);
                SetWindowPos(g_Supervisor.mainWindow, 0, 0, 0, 640, 480, SWP_FRAMECHANGED);
                WINNLSEnableIME(0, FALSE);
                while (ShowCursor(FALSE) >= 0) {}
                SetCursor(0);
                g_Supervisor.appInactive = 0;
            }
        }
        RestoreSupervisorSurfaces(&Surfaces());
        g_WindowFlags &= ~2u;
    }

shutdownFrame:
    g_MpwConfig.f1d = (g_WindowFlags >> 2) & 3;
    if (g_MpwConfig.f1d != 0) {
        GetWindowRect(g_Supervisor.mainWindow, &g_Supervisor.mainWindowRect);
        g_Supervisor.configWindowX = g_Supervisor.mainWindowRect.left;
        g_Supervisor.configWindowY = g_Supervisor.mainWindowRect.top;
    }
    g_MpwSupervisor.Shutdown();
    if (g_Chain)
        DeleteChain(reinterpret_cast<ChainShutdownView *>(g_Chain));
    g_Chain = 0;

shutdown:
    g_SaSoundState = 2;
    SaShutdownSoundThreads();
    g_SmwSoundMgr.Shutdown();
    if (g_AnmManager) {
        EbfAnmMgr *anm = reinterpret_cast<EbfAnmMgr *>(g_AnmManager);
        anm->~EbfAnmMgr();
        ::operator delete(anm);
    }
    g_AnmManager = 0;
    if (Surfaces().firstTextureSurface) {
        Surfaces().firstTextureSurface->Release();
        Surfaces().firstTextureSurface = 0;
    }
    if (Surfaces().secondTextureSurface) {
        Surfaces().secondTextureSurface->Release();
        Surfaces().secondTextureSurface = 0;
    }
    if (Surfaces().backBuffer) {
        Surfaces().backBuffer->Release();
        Surfaces().backBuffer = 0;
    }
    if (g_Supervisor.d3dDevice) {
        g_Supervisor.d3dDevice->Release();
        g_Supervisor.d3dDevice = 0;
    }
    if (g_SupervisorD3D9) {
        g_SupervisorD3D9->Release();
        g_SupervisorD3D9 = 0;
    }
    if (g_Supervisor.mainWindow) {
        ShowWindow(g_Supervisor.mainWindow, SW_HIDE);
        MoveWindow(g_Supervisor.mainWindow, 0, 0, 0, 0, FALSE);
        DestroyWindow(g_Supervisor.mainWindow);
        g_Supervisor.mainWindow = 0;
    }
    while (ShowCursor(TRUE) < 0) {}
    if (result == 2) {
        g_GameErrorContext.cursor = g_GameErrorContext.buffer;
        g_GameErrorContext.buffer[0] = '\0';
        g_GameErrorContext.Log("\x8d\xc4\x8bN\x93\xae\x82\xf0\x97v\x82\xb7\x82\xe9\x83I\x83v\x83V\x83\x87\x83\x93\x82\xaa\x95\xcf\x8dX\x82\xb3\x82\xea\x82\xbd\x82\xcc\x82\xc5\x8d\xc4\x8bN\x93\xae\x82\xb5\x82\xdc\x82\xb7\r\n");
        if (!g_Supervisor.cursorAlwaysVisible)
            WINNLSEnableIME(0, TRUE);
        for (int i = 0; i < 60; ++i) {
            if (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        g_Supervisor.flags &= ~0x180u;
        goto restart;
    }

    strcpy(path, g_WswSupervisor.appDataPath);
    strcat(path, "th128.cfg");
    FileSystem::WriteDataToFile(path, &g_MpwConfig, sizeof(g_MpwConfig));
    timeEndPeriod(1);
    strcpy(path, g_WswSupervisor.appDataPath);
    strcat(path, "log.txt");
    FlushGameErrorLog(path);
    g_Supervisor.flags &= ~0x8000u;
    {
        CRITICAL_SECTION *section = g_Supervisor.criticalSections;
        int remaining = sizeof(g_Supervisor.criticalSections) / sizeof(*section);
        do {
            DeleteCriticalSection(section++);
        } while (--remaining != 0);
    }
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_WswSavedScreenSave, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, g_WswSavedLowPower, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, g_WswSavedPowerOff, 0, SPIF_SENDCHANGE);
    WINNLSEnableIME(0, TRUE);
    if (g_AppStartupAllocation != NULL)
        delete g_AppStartupAllocation;
    return 0;
}
