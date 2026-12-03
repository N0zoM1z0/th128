#include "AnmManager.hpp"
#include "BgmFadeDispatch.hpp"
#include "Chain.hpp"
#include "EndingScript.hpp"
#include "EndingLifetime.hpp"
#include "InputBatch1.hpp"
#include "SoundUpdateBatch.hpp"

#include <windows.h>
#include "EndingMeshHelpers.hpp"
#include "GameThreadFactory.hpp"
#include "GameThreadHelpers.hpp"
#include "LaserMotherHelpers.hpp"
#include "MotherExit.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "TitleArchiveHelpers.hpp"
#include "TitleShutdown.hpp"

void ScreenshotDebugLog(const char *, ...);
namespace th128 {
extern int g_RequestedTitleMode;

// Partial view rooted at the receiver used by Supervisor chain registration.
struct SupervisorSceneTransition
{
    unsigned char unknown0[0x554];
    int currentScene;
    int nextScene;
    int previousScene;
    unsigned char unknown560[4];
    int restarting;
    unsigned char unknown568[0x590 - 0x568];
    unsigned int flags;
    unsigned char unknown594[0x800 - 0x594];
    int loadingThreadState;
    unsigned char unknown804[8];
    int shutdownState;
    CRITICAL_SECTION locks[12];
    unsigned char lockDepth[12];
    unsigned char unknown93C[0x9A8 - 0x93C];
    LmMother *mother;
    unsigned char unknown9AC[0x9C0 - 0x9AC];
    DWORD clearColor;

    int Apply();
};

// The scene dispatcher is still a codegen frontier in this callback context.
int SupervisorSceneTransition::Apply()
{
    if (currentScene != nextScene)
    {
        if (flags & 0x8000u)
        {
            EnterCriticalSection(&locks[5]);
            ++lockDepth[5];
        }
        previousScene = currentScene;
        ScreenshotDebugLog("scene %d -> %d\r\n", currentScene, nextScene);
        clearColor = 0xFF000000u;
        switch (nextScene)
        {
        case 0:
            nextScene = 1;
            mother = LmMother::Create();
            if (mother != NULL)
                break;
            nextScene = 3;
            // Initialization failure follows the normal exit path.
        case 3:
            ExitMotherScenes();
            g_SpSupervisor.UnlockCritSec(5);
            return 4;
        case 4:
            switch (currentScene)
            {
            case 7: GtGameThread::DestroyGlobal();
            case 1:
            case 2: TitleInf::Create(); break;
            case 15: DestroyEndingLifetimeOwner(); TitleInf::Create(); break;
            }
            break;
        case 16:
            switch (currentScene)
            {
            case 15: DestroyEndingLifetimeOwner(); break;
            case 7: GtGameThread::DestroyGlobal(); break;
            case 2: break;
            default: goto finishSwitch;
            }
            nextScene = 4;
            g_RequestedTitleMode = 3;
            TitleInf::Create();
            break;
        case 7:
            if (currentScene == 4)
                TaTitleMgrExact::DestroyGlobal();
            restarting = 1;
            CreateGameThread(0);
            break;
        case 13:
            if (currentScene == 4)
                TaTitleMgrExact::DestroyGlobal();
            nextScene = 7;
            restarting = 1;
            CreateGameThread(1);
            break;
        case 12:
        {
            int replay = g_GtGameThread->isReplay;
            restarting = 0;
            if (currentScene == 7)
                GtGameThread::DestroyGlobal();
            nextScene = 7;
            CreateGameThread(replay);
            break;
        }
        case 10:
            GtGameThread::DestroyGlobal();
            restarting = 1;
            nextScene = 7;
            SpSyncStageInfoPtr();
            CreateGameThread(0);
            break;
        case 11:
            GtGameThread::DestroyGlobal();
            restarting = 1;
            nextScene = 7;
            SpSyncStageInfoPtr();
            CreateGameThread(1);
            break;
        case 14:
            GtGameThread::DestroyGlobal();
            restarting = 1;
            nextScene = 7;
            CreateGameThread(0);
            break;
        case 15:
            if (currentScene == 7)
                GtGameThread::DestroyGlobal();
            EndMgr::Create();
            break;
        case 17:
            ExitMotherScenes();
            g_SpSupervisor.UnlockCritSec(5);
            return 5;
        }
    finishSwitch:
        currentScene = nextScene;
        if (flags & 0x8000u)
        {
            LeaveCriticalSection(&locks[5]);
            --lockDepth[5];
        }
    }
    return 1;
}
}

namespace th128 {
struct SupervisorWindowFlags
{
    unsigned int unusedBit0 : 1;
    unsigned int pendingModeChange : 1;
    unsigned int mode : 2;
};

extern SupervisorWindowFlags g_SupervisorWindowFlags;
extern int g_WindowModeCooldown;

int __fastcall SupervisorSceneCalc(void *arg)
{
    SupervisorSceneTransition *state = static_cast<SupervisorSceneTransition *>(arg);
    if ((state->flags & 0x180u) == 0x80u && state->loadingThreadState == 0)
        g_Sp4D33C0 = 3;

    g_SubSoundMgr.Update();
    UpdateBgmFade();
    Ib1PollInputMain();
    if (AnmManager::ProcessPendingAnms() != 0)
        return 4;

    if (g_WindowModeCooldown == 0 || --g_WindowModeCooldown <= 0)
    {
        if (g_EndingPressedInput & 0x800000u)
        {
            g_SupervisorWindowFlags.pendingModeChange = 1;
            ++g_SupervisorWindowFlags.mode;
        }
    }

    if (state->shutdownState != 0)
        return state->shutdownState == 2 ? 4 : 1;
    const int result = state->Apply();
    if (result != 1)
        return result;
    return 1;
}
}
