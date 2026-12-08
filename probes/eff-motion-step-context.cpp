// The motion step beside the exact StepPosition context, which is reached
// only through a pointer as in its own recipe.
#include "../src/EffectBitmapHelpers.hpp"
#include "../src/CoreMathHelpers.hpp"
int EffMotionStep(EffAnmVmMini *vm);
extern "C" void __stdcall CoreMotionPositionProbe(CoreMotionState *first, CoreMotionState *second);
void (__stdcall *g_CoreMotionPositionProbe)(CoreMotionState *, CoreMotionState *) = &CoreMotionPositionProbe;
static int EffMotionStepRoot(EffAnmVmMini *vm) { return EffMotionStep(vm); }
int (*g_EffMotionStepRoot)(EffAnmVmMini *) = &EffMotionStepRoot;
extern "C" int __stdcall EffMotionStepProbe(EffAnmVmMini *vm, CoreMotionState *a, CoreMotionState *b)
{
    g_CoreMotionPositionProbe(a, b);
    return g_EffMotionStepRoot(vm);
}
