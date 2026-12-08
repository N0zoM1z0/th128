// Virtual dispatch keeps the slot's standard thiscall convention.
#include "../src/LaserCurveMotion.hpp"
extern "C" int __stdcall LaserCurveMotionProbe(th128::LaserCurveMotion *laser)
{
    th128::LaserCurveMotion local;
    return laser->AngularStep() + local.AngularStep();
}
