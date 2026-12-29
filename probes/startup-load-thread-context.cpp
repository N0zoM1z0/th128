// The thread is started by address, as the startup owner does it.

#include "../src/StartupLoadThread.hpp"
#include "../src/FileSystem.hpp"
#include "../src/ZeroCallMedium9.hpp"
#include "../src/AsciiStartup.hpp"
#include "../src/SoundMgrWave.hpp"
#include "../src/AnmVm.hpp"
#include "../src/Supervisor.hpp"
#include <windows.h>
th128::StartupOwner *g_StartupOwner;
th128::RswScoreFile *g_StartupScoreFile;
AnmVm *volatile g_AnmVmProbe;
th128::AsciiStartup *volatile g_AsciiStartupProbe;
// These callees have other callers in the game. Give each an opaque one so that
// their arguments are not propagated into them.
unsigned char *(__stdcall *volatile g_OpenPathProbe)(const char *, int *, int);
int (__stdcall *volatile g_FileExistsProbe)(const char *);
Zc9SoundMgr *volatile g_SoundMgrProbe;
th128::SmwSoundMgr *volatile g_ArchiveSoundProbe;
extern "C" int __stdcall StartupLoadThreadProbe()
{
    HANDLE thread = CreateThread(0, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(th128::Ow23MotherThread), 0, 0, 0);
    g_AsciiStartupProbe = th128::CreateAsciiStartup();
    delete g_AsciiStartupProbe;
    // The sprite constructor has many callers in the game.
    g_AnmVmProbe = new AnmVm();
    g_AnmVmProbe = new AnmVm[4];
    g_OpenPathProbe = FileSystem::OpenPath;
    g_FileExistsProbe = FileSystem::FileExists;
    Zc9SoundResetAndVolume(g_SoundMgrProbe);
    g_FileExistsProbe("probe");
    // Keep the archive receiver live through LTCG, as in the retail caller.
    if (g_ArchiveSoundProbe != 0)
        g_ArchiveSoundProbe->StartStreamingBgm("thbgm.dat");
    return thread != 0 && g_OpenPathProbe("probe", 0, 0) != 0;
}
