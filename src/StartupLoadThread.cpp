#include "AsciiStartup.hpp"
#include "AnmManager.hpp"
#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "OpusWave22.hpp"
#include "ReplayScoreWave.hpp"
#include "SoundMgrWave.hpp"
#include "ZeroCallMedium9.hpp"
#include "StartupLoadThread.hpp"
#include "Supervisor.hpp"

#include <string.h>

namespace th128 {
namespace {
// Fields of g_Supervisor (0x004D2E60) that the loader thread fills or reads.
struct LoaderSupervisorState {
    unsigned char unknown0000[0x208];
    unsigned char options;              // +0208
    unsigned char unknown0209[0x560 - 0x209];
    int startupResult;                  // +0560
    unsigned char unknown0564[0x590 - 0x564];
    AnmResource *textAnm;               // +0590
};
__forceinline AsciiStartup *StartAsciiOwner()
{
    AsciiStartup *owner = new AsciiStartup();
    if (owner->Initialize() != 0) {
        delete owner;
        return 0;
    }
    return owner;
}
}

// 0x00432F50, the loader thread of the startup owner: fonts, sound archive,
// front/bullet animations and the score file, then release its callbacks.
unsigned int __cdecl Ow23MotherThread(void *)
{
    StartupOwner *const owner = g_StartupOwner;
    LoaderSupervisorState &supervisor = reinterpret_cast<LoaderSupervisorState &>(g_Supervisor);

    owner->signature = AnmManager::PreloadAnm(1, "sig.anm");
    if (owner->signature == 0)
        goto failed;
    owner->drawElem->flags |= 2U;
    owner->signatureReady = 1;

    if (StartAsciiOwner() == 0) {
        g_GameErrorContext.Log("error : \x95\xb6\x8e\x9a\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n");
        goto failed;
    }

    owner->textStarted = 1;
    supervisor.textAnm = AnmManager::PreloadAnm(0, "text.anm");
    if (supervisor.textAnm == 0)
        goto failed;

    SmwSoundMgr &sound = g_SmwSoundMgr;
    sound.trackTable1984 = reinterpret_cast<SmwTrackInfo *>(FileSystem::OpenPath("../../bgm/thbgm.fmt", 0, 0));
    if (sound.trackTable1984 == 0)
        g_GameErrorContext.Log("error : BGM \x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n");
    Zc9SoundResetAndVolume(reinterpret_cast<Zc9SoundMgr *>(&sound));
    if (FileSystem::FileExists("thbgm.dat")) {
        if ((supervisor.options & 0x10) == 0)
            sound.StartStreamingBgm("thbgm.dat");
        else
            strcpy(sound.bgmFileName532c, "thbgm.dat");
    }

    Ow22PreloadFrontAndBulletAnm();
    owner->calcElem->flags |= 2U;
    g_StartupScoreFile = new RswScoreFile();
    return 0;

failed:
    supervisor.startupResult = 3;
    owner->calcElem->flags |= 2U;
    return 0;
}
}
