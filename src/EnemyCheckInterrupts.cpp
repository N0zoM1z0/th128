#include "EnemyCheckInterrupts.hpp"

namespace th128 {

const char *EciEnemy::CheckInterrupts() {
    displayHp = hp;
    interruptHp = 0;
    for (unsigned int i = 0; i < 8; i++) {
        if (interrupts[i].hp >= 0) {
            displayHp = hp - interrupts[i].hp;
            interruptHp = interrupts[i].hp;
            if (hp <= interrupts[i].hp) {
                hp = interrupts[i].hp;
                interrupts[i].hp = -1;
                timer.Reset(0);
                flags &= ~0x02000000U;
                return interrupts[i].hpSub;
            }
            break;
        }
    }

    for (unsigned int i = 0; i < 8; i++) {
        if (interrupts[i].hp >= 0 && interrupts[i].time > 0) {
            int rem = interrupts[i].time - timer.current;
            int sec = rem / 60;
            g_EciGui->bossTimerSec = (sec > 99) ? 99 : sec;
            g_EciGui->bossTimerFrac = (sec > 99) ? 99 : ((rem % 60) * 100) / 60;
            if (timer.current < interrupts[i].time) {
                return 0;
            }
            hp = interrupts[i].hp;
            interrupts[i].hp = -1;
            timer.Reset(0);
            flags |= 0x02000000U;
            if ((g_EciSpellcard->flags & 0x10U) == 0) {
                if ((g_EciSpellcard->flags & 1U) != 0) {
                    if (g_EciSpellcard->timer >= 60) {
                        g_EciSpellcard->bonus = 0;
                        g_EciSpellcard->flags &= ~0x46U;
                    } else if (g_EciPlayer->field3C != 0) {
                        g_EciSpellcard->flags |= 0x40U;
                    }
                }
                g_EciEnemyManager->field18 = 0;
            }
            return interrupts[i].timeSub;
        }
    }
    return 0;
}

} // namespace th128
