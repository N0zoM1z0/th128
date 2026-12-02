#include "FreezePulse.hpp"
#include "CardIceHelpers.hpp"
#include "BombGridReset.hpp"
#include "SoundManager.hpp"
namespace th128 {
int FreezePulse::Update()
{
    motion.UpdateVelocity();
    motion.StepPosition();
    if (timer.current >= (g_CardEffectMgr->field6B200 - 2000) / 80) {
        g_AnmManager->StopVmById(vmId, 1);
        if (ResetBombTrackedObjects() == 0 && g_AnmManager->GetVmById(vmId) == 0) {
            vmId.id = 0;
            active = 0;
            return 1;
        }
        g_SoundManager.PlaySfx(71);
        active = 0;
        return 1;
    }
    timer.Increment();
    return 0;
}
}
