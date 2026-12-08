// Virtual dispatch keeps the slot's standard thiscall convention.
#include "../src/LaserCurveMotion.hpp"
extern "C" int __stdcall LaserCurveMotionProbe(th128::LaserCurveMotion *laser)
{
    th128::LaserInfiniteDraw *infinite = reinterpret_cast<th128::LaserInfiniteDraw *>(laser);
    infinite->Draw();
    th128::LaserCurveMotion local;
    th128::LaserLineBurst line;
    th128::LaserCurveBurst curve;
    return laser->AngularStep() + local.AngularStep() + line.BurstStep() + curve.BurstStep();
}
