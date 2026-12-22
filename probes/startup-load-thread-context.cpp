// The thread is started by address, as the startup owner does it.

#include "../src/StartupLoadThread.hpp"
#include "../src/FileSystem.hpp"
#include "../src/ZeroCallMedium9.hpp"
#include "../src/AsciiStartup.hpp"
#include "../src/AnmVm.hpp"
#include "../src/Supervisor.hpp"
#include <windows.h>
th128::StartupOwner *g_StartupOwner;
unsigned char *g_StartupBgmFormat;
char g_StartupBgmArchiveName[16];
th128::RswScoreFile *g_StartupScoreFile;
volatile int g_BgmArchiveSink;
AnmVm *volatile g_AnmVmProbe;
th128::AsciiStartup *volatile g_AsciiStartupProbe;
// These callees have other callers in the game. Give each an opaque one so that
// their arguments are not propagated into them.
unsigned char *(__stdcall *volatile g_OpenPathProbe)(const char *, int *, int);
int (__stdcall *volatile g_FileExistsProbe)(const char *);
Zc9SoundMgr *volatile g_SoundMgrProbe;
th128::BgmArchiveOwner *volatile g_BgmArchiveProbe;
__declspec(noinline) void th128::BgmArchiveOwner::OpenArchive()
{
    g_BgmArchiveSink += *reinterpret_cast<int *>(this);
}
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
    g_BgmArchiveProbe->OpenArchive();
    return thread != 0 && g_OpenPathProbe("probe", 0, 0) != 0;
}
