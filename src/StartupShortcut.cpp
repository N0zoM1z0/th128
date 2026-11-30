#include "StartupShortcut.hpp"
#include "Win32SysWave.hpp"
#include "FileSystem.hpp"
#include <string.h>

namespace th128 {
int CheckStartupShortcut() {
    STARTUPINFOA si;
    si.cb = sizeof(si);
    memset(&si.lpReserved, 0, sizeof(si) - 4);
    char exePath[261];
    char titlePath[261];
    GetModuleFileNameA(0, exePath, 261);
    GetConsoleTitleA(titlePath, 261);
    GetStartupInfoA(&si);
    if (si.lpTitle != 0) {
        char *dot = strrchr(si.lpTitle, '.');
        if (FileSystem::FileExists(si.lpTitle) && dot != 0) {
            if (_stricmp(dot, ".lnk") == 0) {
                do {
                    WswResolveShortcut(si.lpTitle, titlePath, MAX_PATH);
                } while (_stricmp(strrchr(titlePath, '.'), ".lnk") == 0);
            } else {
                strcpy(titlePath, si.lpTitle);
            }
            if (strcmp(exePath, titlePath) != 0)
                g_WswLaunchedFromShortcut = 1;
        }
        g_WswFlags &= ~0x40u;
    } else {
        g_WswFlags |= 0x40u;
    }
    return g_WswGlobal4db7e8 != 0 ? 0 : -1;
}
}
