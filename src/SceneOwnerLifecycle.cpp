#include "SceneFlash.hpp"
#include "AsciiInfCore.hpp"
#include "AnmResource.hpp"
#include "Supervisor.hpp"
#include "CleanBatchC.hpp"
#include <stdlib.h>

namespace th128 {

extern unsigned int g_SceneLifecycleGameFlags;
extern SceneFlashOwner *g_ScenePrimaryOwner;

static inline void CutSceneEntry(Chain *chain, ChainElem *entry) {
    if (entry != NULL) {
        g_Supervisor.EnterCriticalSection(0);
        CbcChainCut(reinterpret_cast<CbcChain *>(chain),
                    reinterpret_cast<CbcChainElem *>(entry));
        g_Supervisor.LeaveCriticalSection(0);
    }
}

SceneFlashOwner::~SceneFlashOwner() {
    CutSceneEntry(g_Chain, calcElement);
    CutSceneEntry(g_Chain, drawElement);
    CutSceneEntry(g_Chain, secondaryElement);
    if (stageData != NULL) {
        free(stageData);
        stageData = NULL;
    }
    if (rawStageData != NULL) {
        free(rawStageData);
        rawStageData = NULL;
    }
    rawStageData = NULL;
    if (backgroundData != NULL) {
        free(backgroundData);
        backgroundData = NULL;
    }
    StageBgMini *ownedBackground = background;
    if (ownedBackground != NULL) {
        ownedBackground->Cleanup();
        delete ownedBackground;
        background = NULL;
    }
    if ((g_SceneLifecycleGameFlags & 1u) == 0) {
        int slot = (resourceFlags & 1u) + 3;
        if (slot >= 0 && (unsigned int)slot < 38) {
            AnmResource **resource = &g_AnmManager->loadedAnms[slot];
            if (*resource != NULL) {
                (*resource)->Release();
                delete *resource;
                *resource = NULL;
            }
        }
    }
    if (g_ScenePrimaryOwner == this)
        g_ScenePrimaryOwner = NULL;
    if (g_SceneFlashOwner == this)
        g_SceneFlashOwner = NULL;
}

} // namespace th128
