#include "DebugMenuLifecycle.hpp"
#include "EffectBitmapHelpers.hpp"
#include "BulletEntryLifecycle.hpp"
#include "CleanBatchD.hpp"
#include <new>
typedef int (__stdcall *MenuRegistration)(CbdChainOwner *);
#include "EhBatchF.hpp"
#include "LifecycleWaveA.hpp"
#include "DebugMenuOwnedPools.hpp"
#include "MediumCleanWave.hpp"
extern "C" th128::DebugMenuLifecycle *__stdcall BulletEntryLifecycleProbe(th128::DebugMenuLifecycle *menu,
    th128::GuiStageState *gui, th128::EbfPlayer *player, th128::DebugMenuBulletPool *bullets,
    th128::LwaEnemyMgr *enemies, th128::DebugMenuItemPool *items,
    th128::McwSoundTest *sound, ThreadInf *thread, EffPtrArray *array, ChainElem *entry, void *storage, MenuRegistration *registration, int count)
{
    *registration = CbdReg411040;
    th128::ReleaseDebugMenuOwner(menu);
    gui->~GuiStageState();
    player->~EbfPlayer();
    bullets->~DebugMenuBulletPool();
    enemies->~LwaEnemyMgr();
    items->~DebugMenuItemPool();
    sound->~McwSoundTest();
    thread->Stop();
    array->FreeAll();
    g_Chain->Cut(entry);
    new (storage) th128::DebugMenuLifecycle();
    th128::BulletEntryLifecycle *entries = new th128::BulletEntryLifecycle[count];
    delete[] entries;
    return th128::CreateDebugMenuOwner();
}
