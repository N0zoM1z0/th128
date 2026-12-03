#include "GameErrorContext.hpp"

#include <windows.h>

struct IDirect3D9;
extern "C" __declspec(dllimport) IDirect3D9 *WINAPI Direct3DCreate9(UINT sdkVersion);
extern IDirect3D9 *g_SupervisorD3D9;

int __cdecl InitializeDirect3D()
{
    const UINT direct3DSdkVersion = 32;
    g_SupervisorD3D9 = Direct3DCreate9(direct3DSdkVersion);
    if (g_SupervisorD3D9 == NULL)
    {
        g_GameErrorContext.Fatal("Direct3D "
            "\x83\x49\x83\x75\x83\x57\x83\x46\x83\x4e\x83\x67\x82\xcd"
            "\x89\xbd\x8c\xcc\x82\xa9\x8d\xec\x90\xac\x8f\x6f\x97\x88"
            "\x82\xc8\x82\xa9\x82\xc1\x82\xbd\r\n");
        return 1;
    }
    return 0;
}
