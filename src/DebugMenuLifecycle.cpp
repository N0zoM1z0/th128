#include "DebugMenuLifecycle.hpp"
#include "EffectBitmapHelpers.hpp"
#include "Supervisor.hpp"
#include "EhBatchF.hpp"
#include "LifecycleWaveA.hpp"
#include "DebugMenuOwnedPools.hpp"
#include "MediumCleanWave.hpp"
namespace th128 {
// C linkage is a source hypothesis for the target array owners' omitted
// unwind frames under VC10 /EHsc; the original language linkage is unknown.
extern "C" void __fastcall UnlinkChainEntry(Chain *, ChainElem *);
namespace {
inline void CutMenuEntry(Chain *chain, ChainElem *entry)
{
    if (entry != 0) {
        g_Supervisor.EnterCriticalSection(0);
        UnlinkChainEntry(chain, entry);
        g_Supervisor.LeaveCriticalSection(0);
    }
}
}
DebugMenuBulletPool::~DebugMenuBulletPool()
{
    CutMenuEntry(g_Chain, calcElement);
    CutMenuEntry(g_Chain, drawElement);
    g_AnmManager->MarkResourceVmsForDelete(resource);
    g_DebugMenuBulletPool = 0;
}
DebugMenuItemPool::~DebugMenuItemPool()
{
    CutMenuEntry(g_Chain, calcElement);
    CutMenuEntry(g_Chain, drawElement);
    g_DebugMenuItemPool = 0;
}
DebugMenuLifecycle::~DebugMenuLifecycle()
{
    reinterpret_cast<EffPtrArray *>(this)->FreeAll();
    CutMenuEntry(g_Chain, calcElement);
    CutMenuEntry(g_Chain, drawElement);
    GuiStageState *gui = g_GuiStageState;
    if (gui != 0) {
        gui->~GuiStageState();
        ::operator delete(gui);
    }
    EbfPlayer *player = g_EbfPlayer;
    if (player != 0) {
        player->~EbfPlayer();
        ::operator delete(player);
    }
    DebugMenuBulletPool *bullets = g_DebugMenuBulletPool;
    if (bullets != 0) {
        bullets->~DebugMenuBulletPool();
        ::operator delete(bullets);
    }
    LwaEnemyMgr *enemies = g_LwaEnemyMgr;
    if (enemies != 0) {
        enemies->~LwaEnemyMgr();
        ::operator delete(enemies);
    }
    DebugMenuItemPool *items = g_DebugMenuItemPool;
    if (items != 0) {
        items->~DebugMenuItemPool();
        ::operator delete(items);
    }
    McwSoundTest *sound = g_McwSoundTest;
    if (sound != 0) {
        sound->~McwSoundTest();
        ::operator delete(sound);
    }
    g_DebugMenuLifecycle = 0;
}
}
