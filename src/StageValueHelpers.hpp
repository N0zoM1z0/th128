#pragma once
#include "ZunTimer.hpp"
#include "ZunMath.hpp"

namespace th128 {
struct StageValueOwner {
    unsigned char unknown[0x438D8];
    ZunTimer timer;
};
extern StageValueOwner *g_StageValueOwner;
void __stdcall SetStageValueTimer(int value);

struct StageScreenPoint {
    float x, y, z;
    StageScreenPoint() {}
};
StageScreenPoint *GetStageScreenPoint(const ZunVec3 *position);
}
