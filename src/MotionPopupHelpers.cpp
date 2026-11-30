#include "MotionPopupHelpers.hpp"

namespace th128 {
void __stdcall ShowNumericPopup(const ZunVec3 *position, int value, int style) {
    NumericPopupManager *manager = g_NumericPopupManager;
    if (manager->nextEntry >= 10)
        manager->nextEntry = 0;
    NumericPopupEntry *entry = &manager->entries[manager->nextEntry];
    entry->active = 1;
    int count = 0;
    if (value >= 0) {
        if (value != 0) {
            do {
                entry->digits[count++] = (unsigned char)(value % 10);
                value /= 10;
            } while (value != 0);
        }
        if (count == 0) {
            entry->digits[0] = 0;
            count = 1;
        }
    } else {
        entry->digits[0] = 10;
        count = 1;
    }
    entry->digitCount = (unsigned char)count;
    entry->style = style;
    entry->timer.Initialize();
    entry->timer.currentF = 0.0f;
    entry->timer.current = 0;
    entry->timer.previous = -1;
    entry->position = *position;
    ++manager->nextEntry;
}

int TimedBulletMove::MoveAndResetTimer() {
    if (timer.current >= duration) {
        flags &= ~9u;
        return 1;
    }
    ZunVec3 delta;
    delta.x = movement.x * g_TimeScale;
    delta.y = movement.y * g_TimeScale;
    delta.z = movement.z * g_TimeScale;
    position += delta;
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
    return 0;
}
}
