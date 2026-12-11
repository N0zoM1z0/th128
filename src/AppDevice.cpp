#include "AppDevice.hpp"
#include "AnmManager.hpp"
#include "AnmViewport.hpp"
#include "GameErrorContext.hpp"
#include "LzssStreamHelpers.hpp"
#include "MotherPauseWave.hpp"
#include "Supervisor.hpp"
#include "SupervisorRenderState.hpp"
#include "Win32SysWave.hpp"
#include "ZeroCallMedium2.hpp"

#include <string.h>

extern IDirect3D9 *g_SupervisorD3D9;   // 0x004D2E6C
extern unsigned int g_WindowFlags;    // 0x004D59A8

extern "C" {
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixLookAtLH(
    D3DMATRIX *, const ZunVec3 *, const ZunVec3 *, const ZunVec3 *);
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(
    D3DMATRIX *, float, float, float, float);
}

namespace th128 {

extern int g_AppQuit;                 // 0x004D3974
extern int g_RefreshChangeActive;      // 0x004D33E8
extern int g_AppDeviceField58C;        // 0x004D33EC
extern D3DCAPS9 g_AppDeviceCaps;        // 0x004D3404

namespace {
struct AppDeviceView {
    D3DMATRIX view;                      // 0x004D2EC4
    D3DMATRIX projection;                // 0x004D2F04
    D3DVIEWPORT9 viewport;                // 0x004D2F44
    D3DPRESENT_PARAMETERS presentation;   // 0x004D2F5C
};
typedef char AppPresentationOffset[(offsetof(AppDeviceView, presentation) == 0x98) ? 1 : -1];

inline AppDeviceView &DeviceView()
{
    return *reinterpret_cast<AppDeviceView *>(reinterpret_cast<unsigned char *>(&g_Supervisor) + 0x64);
}
}

int InitializeAppDevice()
{
    D3DPRESENT_PARAMETERS pp;
    D3DDISPLAYMODE desktop;
    bool checkTextureFormat = true;
    enum Backend { hardware, software, reference, unavailable };
    Backend backend;
    memset(&pp, 0, sizeof(pp));
    g_SupervisorD3D9->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &desktop);
    g_AppDesktopMode.Width = desktop.Width;
    g_AppDesktopMode.Height = desktop.Height;
    g_AppDesktopMode.RefreshRate = desktop.RefreshRate;
    g_AppDesktopMode.Format = desktop.Format;

    if (g_MpwConfig.f1d != 0) {
        if (desktop.RefreshRate != 60) {
            g_GameErrorContext.Log("\x83\x8a\x83\x74\x83\x8c\x83\x62\x83\x56\x83\x85\x83\x8c\x81\x5b\x83\x67\x82\xaa" "60Hz" "\x82\xc5\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\r\n");
            g_WindowFlags &= ~0x10u;
        }
    }

    if (g_MpwConfig.f1d == 0) {
        if (g_Zc2CfgFlags & 1) {
            pp.BackBufferFormat = D3DFMT_R5G6B5;
            g_MpwConfig.f1a = 1;
        } else if (g_MpwConfig.f1a == 0xff) {
            pp.BackBufferFormat = D3DFMT_X8R8G8B8;
            g_MpwConfig.f1a = 0;
            g_GameErrorContext.Log("\x8f\x89\x89\xf1\x8b\x4e\x93\xae\x81\x41\x89\xe6\x96\xca\x82\xf0 32Bits \x82\xc5\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n");
        } else {
            pp.BackBufferFormat = g_MpwConfig.f1a ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
        }

        if (g_WswLaunchedFromShortcut) {
            g_MpwSupFlag3e4 = 1;
        }
        if (g_MpwSupFlag3e4 == 0) {
            pp.FullScreen_RefreshRateInHz = 60;
            if (g_WindowFlags & 0x10)
                pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            else
                pp.PresentationInterval = g_Supervisor.configFrameSkip == 3 ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
            g_GameErrorContext.Log("\x83\x8a\x83\x74\x83\x8c\x83\x62\x83\x56\x83\x85\x83\x8c\x81\x5b\x83\x67\x82\xf0" "60Hz" "\x82\xc9\x95\xcf\x8d\x58\x82\xf0\x8e\x8e\x82\xdd\x82\xdc\x82\xb7\r\n");
            pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
        } else {
            pp.FullScreen_RefreshRateInHz = 0;
            pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
            pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            g_GameErrorContext.Log("VSync\x94\xf1\x93\xaf\x8a\xfa\x89\xc2\x94\x5c\x82\xa9\x82\xc7\x82\xa4\x82\xa9\x82\xf0\x8e\x8e\x82\xdd\x82\xdc\x82\xb7\r\n");
        }
    } else {
        pp.BackBufferFormat = desktop.Format;
        pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
        pp.PresentationInterval = (g_WindowFlags & 0x10) || g_Supervisor.configFrameSkip == 3 || desktop.RefreshRate != 60
            ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
        pp.Windowed = TRUE;
    }

    g_Supervisor.flags |= 2;
    pp.BackBufferWidth = 640;
    pp.BackBufferHeight = 480;
    pp.EnableAutoDepthStencil = TRUE;
    pp.AutoDepthStencilFormat = D3DFMT_D16;
    pp.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    g_RefreshChangeActive = 1;
    {
        int retrying = 0;
        for (;;) {
            if ((g_Zc2CfgFlags & 2) == 0) {
                if (SUCCEEDED(g_SupervisorD3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
                    g_Supervisor.mainWindow, D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, &g_Supervisor.d3dDevice))) {
                    backend = hardware;
                    break;
                }
                if (retrying)
                    g_GameErrorContext.Log("T&L HAL \x82\xcd\x8e\x67\x97\x70\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc5\x82\xb7\r\n");

                if (SUCCEEDED(g_SupervisorD3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
                    g_Supervisor.mainWindow, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &g_Supervisor.d3dDevice))) {
                    backend = software;
                    break;
                }
                if (retrying)
                    g_GameErrorContext.Log("HAL \x82\xe0\x8e\x67\x97\x70\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc5\x82\xb7\r\n");
            }
            if (SUCCEEDED(g_SupervisorD3D9->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_REF,
                g_Supervisor.mainWindow, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &g_Supervisor.d3dDevice))) {
                backend = reference;
                break;
            }
            if (g_MpwSupFlag3e4 == 0) {
                g_GameErrorContext.Log("\x83\x8a\x83\x74\x83\x8c\x83\x62\x83\x56\x83\x85\x83\x8c\x81\x5b\x83\x67\x82\xaa\x95\xcf\x8d\x58\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
                pp.FullScreen_RefreshRateInHz = 0;
                g_RefreshChangeActive = 0;
                retrying = 1;
            } else if (pp.PresentationInterval == D3DPRESENT_INTERVAL_ONE) {
                pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            } else {
                backend = unavailable;
                break;
            }
        }
    }
    if (backend == unavailable) {
        g_GameErrorContext.Fatal("Direct3D \x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73\x81\x41\x82\xb1\x82\xea\x82\xc5\x82\xcd\x83\x51\x81\x5b\x83\x80\x82\xcd\x8f\x6f\x97\x88\x82\xdc\x82\xb9\x82\xf1\r\n");
        if (g_SupervisorD3D9) {
            g_SupervisorD3D9->Release();
            g_SupervisorD3D9 = 0;
        }
        return 1;
    } else if (backend == reference) {
        g_GameErrorContext.Log("REF \x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\x82\xaa\x81\x41\x8f\x64\x82\xb7\x82\xac\x82\xc4\x8b\xb0\x82\xe7\x82\xad\x83\x51\x81\x5b\x83\x80\x82\xc9\x82\xc8\x82\xe8\x82\xdc\x82\xb9\x82\xf1...\r\n");
        g_Supervisor.flags &= ~1u;
        checkTextureFormat = false;
    } else if (backend == software) {
        g_GameErrorContext.Log("HAL \x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\r\n");
        g_Supervisor.flags &= ~1u;
    } else {
        g_GameErrorContext.Log("T&L HAL \x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x81\x60\x82\xb7\r\n");
        g_Supervisor.flags |= 1;
    }

    {
        ZunVec3 eye;
        eye.x = 320.0f;
        eye.y = -240.0f;
        DeviceView().presentation = pp;
        const float depth = static_cast<float>(240.0 / AnmViewportTan(0.2617993950843811f));
        eye.z = -depth;
        ZunVec3 at = { 320.0f, -240.0f, 0.0f };
        ZunVec3 up = { 0.0f, 1.0f, 0.0f };
        D3DXMatrixLookAtLH(&DeviceView().view, &eye, &at, &up);
        D3DXMatrixPerspectiveFovLH(&DeviceView().projection, 0.5235987901687622f,
            4.0f / 3.0f, 100.0f, 10000.0f);
    }
    g_Supervisor.d3dDevice->SetTransform(D3DTS_VIEW, &DeviceView().view);
    g_Supervisor.d3dDevice->SetTransform(D3DTS_PROJECTION, &DeviceView().projection);
    g_Supervisor.d3dDevice->GetViewport(&DeviceView().viewport);
    g_Supervisor.d3dDevice->GetDeviceCaps(&g_AppDeviceCaps);
    if ((g_AppDeviceCaps.TextureOpCaps & D3DTEXOPCAPS_ADD) == 0)
        g_GameErrorContext.Log("D3DTEXOPCAPS_ADD \x82\xf0\x83\x54\x83\x7c\x81\x5b\x83\x67\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x41\x90\x46\x89\xc1\x8e\x5a\x83\x47\x83\x7e\x83\x85\x83\x8c\x81\x5b\x83\x67\x83\x82\x81\x5b\x83\x68\x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\r\n");
    if (g_AppDeviceCaps.MaxTextureWidth <= 256)
        g_GameErrorContext.Log("512 \x88\xc8\x8f\xe3\x82\xcc\x83\x65\x83\x4e\x83\x58\x83\x60\x83\x83\x82\xf0\x83\x54\x83\x7c\x81\x5b\x83\x67\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x42\x96\x77\x82\xc7\x82\xcc\x8a\x47\x82\xaa\x83\x7b\x83\x50\x82\xc4\x95\x5c\x8e\xa6\x82\xb3\x82\xea\x82\xdc\x82\xb7\x81\x42\r\n");
    if ((g_Zc2CfgFlags & 1) == 0 && checkTextureFormat) {
        if (g_SupervisorD3D9->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
            pp.BackBufferFormat, 0, D3DRTYPE_TEXTURE, D3DFMT_A8R8G8B8) == D3D_OK) {
            g_Supervisor.flags |= 4;
        } else {
            g_Supervisor.flags &= ~4u;
            g_Zc2CfgFlags |= 1;
            g_GameErrorContext.Log("D3DFMT_A8R8G8B8 \x82\xf0\x83\x54\x83\x7c\x81\x5b\x83\x67\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x41\x8c\xb8\x90\x46\x83\x82\x81\x5b\x83\x68\x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\r\n");
        }
    }
    InitializeSupervisorRenderState();
    InitializeAppViewport();
    g_AppQuit = 0;
    g_AppDeviceField58C = 0;
    return 0;
}

void InitializeAppViewport()
{
    AnmManager *manager = g_AnmManager;
    if (manager)
        manager->FlushSpriteBatch();
    D3DVIEWPORT9 &viewport = DeviceView().viewport;
    viewport.MinZ = 0.0f;
    viewport.X = 0;
    viewport.Y = 0;
    viewport.MaxZ = 1.0f;
    viewport.Width = 640;
    viewport.Height = 480;
    g_Supervisor.d3dDevice->SetViewport(&viewport);
    LsClearAndPresentTwice();
}

} // namespace th128
