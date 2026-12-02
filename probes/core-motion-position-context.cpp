#include "../src/CoreMathHelpers.hpp"
extern "C" void __stdcall CoreMotionPositionProbe(CoreMotionState *first, CoreMotionState *second)
{
    first->StepPosition();
    second->ApplyPosition();
}
