#include "../src/StageValueHelpers.hpp"

extern "C" int __stdcall StageValueHelpersProbe(int a, int b, const ZunVec3 *position) {
    th128::SetStageValueTimer(a);
    th128::SetStageValueTimer(b);
    return (int)th128::GetStageScreenPoint(position)->x;
}
