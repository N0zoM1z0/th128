#include "../src/MotionPopupHelpers.hpp"

extern "C" int __stdcall MotionPopupHelpersProbe(th128::TimedBulletMove *a,
    th128::TimedBulletMove *b, const ZunVec3 *position, int value, int style) {
    th128::ShowNumericPopup(position, value, style);
    th128::ShowNumericPopup((const ZunVec3 *)a, value + 1, style + 1);
    return a->MoveAndResetTimer() + b->MoveAndResetTimer();
}
