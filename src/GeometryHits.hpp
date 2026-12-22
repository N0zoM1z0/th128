#pragma once
#include "CoreInputCollision.hpp"

namespace th128 {
int __stdcall HitTestRotatedRectSegment(float cx, float cy, float width, float height, float angle,
                                        float ax, float ay, float bx, float by); // 0x0046BB20
int __stdcall IntersectSegments(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy,
                                float *outX, float *outY);                // 0x0046BD20
}
