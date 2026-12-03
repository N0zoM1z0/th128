#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "PbgArchive.hpp"

#include <stdio.h>

namespace th128 {

extern Pbg::Archive g_SupervisorDataArchive;
extern unsigned char *g_SupervisorDataVersion;
extern int g_SupervisorDataVersionSize;

int LoadSupervisorDataArchive()
{
    if (g_SupervisorDataArchive.Open("th128.dat"))
    {
        char versionFile[128];
        int size;
        sprintf(versionFile, "th128_%.4x%c.ver", 0x100, 'a');
        g_SupervisorDataVersion = FileSystem::OpenPath(versionFile, &size, 0);
        g_SupervisorDataVersionSize = size;
        if (g_SupervisorDataVersion == NULL)
            g_GameErrorContext.Fatal("error : " "\x83\x66\x81\x5b\x83\x5e\x82\xcc\x83\x6f\x81\x5b\x83\x57\x83\x87\x83\x93\x82\xaa\x88\xe1\x82\xa2\x82\xdc\x82\xb7" "\r\n");
        else
            return 0;
    }
    else
    {
        g_GameErrorContext.Fatal("error : " "\x83\x66\x81\x5b\x83\x5e\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x91\xb6\x8d\xdd\x82\xb5\x82\xdc\x82\xb9\x82\xf1" "\r\n");
    }
    return -1;
}

} // namespace th128
