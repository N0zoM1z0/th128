#include "../src/CoreMathHelpers.hpp"

// The game reaches both functions from several small callers that make one
// call each (the effect, shot and enemy motion steps), so no caller aligns
// its own frame and the functions must align theirs.
static __declspec(noinline) void StepEffect(CoreMotionState *motion) { motion->StepPosition(); }
static __declspec(noinline) void StepShot(CoreMotionState *motion) { motion->StepPosition(); }
static __declspec(noinline) void ApplyEnemy(CoreMotionState *motion) { motion->ApplyPosition(); }
static __declspec(noinline) void ApplyBoss(CoreMotionState *motion) { motion->ApplyPosition(); }
static __declspec(noinline) void QuantizeOnly(CoreMotionState *motion) { motion->QuantizePosition(); }

extern "C" void __stdcall CoreMotionPositionProbe(CoreMotionState *first, CoreMotionState *second)
{
    StepEffect(first);
    StepShot(second);
    ApplyEnemy(first);
    ApplyBoss(second);
    QuantizeOnly(first);
}
