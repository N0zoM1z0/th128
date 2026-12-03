#include "AnmVm.hpp"
#include "CleanBatchE.hpp"
#include "SoundAnmHelpers.hpp"
#include "SoundManager.hpp"
#include "TextImageLifetime.hpp"
#include "ZeroCallMedium2.hpp"
#include "ZunTimer.hpp"

#include <mmsystem.h>

void InitializeAnimationRenderer();

namespace th128 {

int LoadSupervisorDataArchive();
extern DWORD g_SupervisorInitTick;
extern unsigned short g_PrimaryRngSeed;
extern unsigned short g_SecondaryRngSeed;
extern Zc2StageCamOwner g_SupervisorGameCameras;
extern DWORD g_LfcClearColor;
extern AnmVm *g_StartupVm;
extern AnmVm *g_SecondaryCompositeVm;
extern AnmVm *g_FinalCompositeVm;
extern void (*g_CompositeFirstHook)();
extern void (*g_CompositeSecondHook)();

int __fastcall InitializeRegisteredSupervisor(void *)
{
    LoadSupervisorDataArchive();
    g_TimeScale = 1.0f;
    g_LfcClearColor = 0xFF000000u;
    g_SupervisorGameCameras.InitGameCameras();
    DWORD now = timeGetTime();
    g_SupervisorInitTick = now;
    g_PrimaryRngSeed = static_cast<unsigned short>(now);
    g_SecondaryRngSeed = static_cast<unsigned short>(now);
    DWORD threadId;
    g_SaSfxThread = CreateThread(NULL, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(SaSfxLoadThread),
        &g_SoundManager, 0, &threadId);
    CbeCreate41f8c0();
    InitializeAnimationRenderer();
    InitializeTextFonts();
    AnmVm *primary = new AnmVm();
    g_StartupVm = primary;
    AnmVm *secondary = new AnmVm();
    g_SecondaryCompositeVm = secondary;
    AnmVm *final = new AnmVm();
    g_FinalCompositeVm = final;
    g_CompositeFirstHook = NULL;
    g_CompositeSecondHook = NULL;
    return 0;
}

} // namespace th128
