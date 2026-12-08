// The bullet entry lifecycle context plus a direct bullet pool construction.
#include "../src/DebugMenuOwnedPools.hpp"
#include <new>
namespace th128 { struct DebugMenuLifecycle; struct GuiStageState; struct EbfPlayer; struct LwaEnemyMgr; struct McwSoundTest; }
struct ThreadInf; struct EffPtrArray; struct MenuRegistration;
extern "C" th128::DebugMenuLifecycle *__stdcall BulletEntryLifecycleProbe(th128::DebugMenuLifecycle *menu,
    th128::GuiStageState *gui, th128::EbfPlayer *player, th128::DebugMenuBulletPool *bullets,
    th128::LwaEnemyMgr *enemies, th128::DebugMenuItemPool *items,
    th128::McwSoundTest *sound, ThreadInf *thread, EffPtrArray *array, ChainElem *entry, void *storage, MenuRegistration *registration, int count);
extern "C" void *__stdcall DebugBulletPoolCtorProbe(void *storage, th128::DebugMenuBulletPool *bullets)
{
    new (bullets) th128::DebugMenuItemPool();
    BulletEntryLifecycleProbe(0, 0, 0, bullets, 0, 0, 0, 0, 0, 0, storage, 0, 1);
    return new (storage) th128::DebugMenuBulletPool();
}
