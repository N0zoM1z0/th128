#include "DebugMenuLifecycle.hpp"
#include "DebugPoolRelease.hpp"
#include "EffectBitmapHelpers.hpp"
#include "EhBatchF.hpp"
#include "LifecycleWaveA.hpp"
#include "DebugMenuOwnedPools.hpp"
#include "MediumCleanWave.hpp"
extern "C" void __stdcall DebugPoolReleaseProbe(th128::DebugMenuLifecycle *menu,
    th128::GuiStageState *gui, th128::EbfPlayer *player, th128::DebugMenuBulletPool *bullets,
    th128::LwaEnemyMgr *enemies, th128::DebugMenuItemPool *items,
    th128::McwSoundTest *sound, ThreadInf *thread, EffPtrArray *array, ChainElem *entry)
{
    th128::DestroyDebugBullets();
    th128::DestroyDebugItems();
    th128::DeleteDebugBulletPool(bullets);
    th128::DeleteDebugItemPool(items);
    th128::DestroyLaserManager();
    menu->~DebugMenuLifecycle();
    gui->~GuiStageState();
    player->~EbfPlayer();
    bullets->~DebugMenuBulletPool();
    enemies->~LwaEnemyMgr();
    items->~DebugMenuItemPool();
    sound->~McwSoundTest();
    thread->Stop();
    array->FreeAll();
    g_Chain->Cut(entry);
}
