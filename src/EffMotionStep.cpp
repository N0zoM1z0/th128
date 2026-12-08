#include "EffectBitmapHelpers.hpp"
#include "CoreMathHelpers.hpp"

// 0x00412350: per-frame step of the motion attached by EffMotionAttach;
// advances the motion and publishes its position to the VM (+0x464).
int EffMotionStep(EffAnmVmMini *vm)
{
    CoreMotionState *motion = static_cast<CoreMotionState *>(vm->extraData);
    motion->UpdateVelocity();
    motion->StepPosition();
    const int *position = reinterpret_cast<const int *>(&motion->pos);
    vm->pos464[0] = position[0];
    vm->pos464[1] = position[1];
    vm->pos464[2] = position[2];
    return 0;
}
