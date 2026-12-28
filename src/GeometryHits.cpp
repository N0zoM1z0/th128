#include "GeometryHits.hpp"
#include "EngineWave1B.hpp"
#include "ZunMath.hpp"

#include <math.h>

namespace th128 {
namespace {
__forceinline void SetPoint(ZunVec3 &point, float x, float y, float z)
{
    point.x = x;
    point.y = y;
    point.z = z;
}

__forceinline void Translate(ZunVec3 &point, float x, float y)
{
    point.x += x;
    point.y += y;
}

__forceinline void RotatePoint(ZunVec3 &point, float angle)
{
    if (angle != 0.0f) {
        const float s = sinf(angle);
        const float c = cosf(angle);
        const float x = point.x * c - point.y * s;
        point.y = point.x * s + point.y * c;
        point.x = x;
    }
}
}

// 0x0046BB20: does the segment (ax, ay)-(bx, by) touch a rotated rectangle?
int __stdcall HitTestRotatedRectSegment(float cx, float cy, float width, float height, float angle,
                                        float ax, float ay, float bx, float by)
{
    if (Ew1bPointInRotatedRect(cx, cy, width, height, angle, ax, ay) == 0) {
        ZunVec3 corners[4];
        SetPoint(corners[0], -width * 0.5, -height * 0.5, 0.0f);
        SetPoint(corners[1], width * 0.5, -height * 0.5, 0.0f);
        SetPoint(corners[2], -width * 0.5, height * 0.5, 0.0f);
        SetPoint(corners[3], width * 0.5, height * 0.5, 0.0f);

        for (int i = 0; i < 4; ++i) {
            RotatePoint(corners[i], angle);
            Translate(corners[i], cx, cy);
        }

        for (int i = 0; i < 4; ++i) {
            if (CiHitTestSegments(corners[i].x, corners[i].y, corners[(i + 1) % 4].x, corners[(i + 1) % 4].y,
                                  ax, ay, bx, by) != 0)
                return 1;
        }
        return 0;
    }
    return 1;
}

// 0x0046BD20: the point where the two segments cross, if they touch.
int __stdcall IntersectSegments(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy,
                                float *outX, float *outY)
{
    if (CiHitTestSegments(ax, ay, bx, by, cx, cy, dx, dy) != 0) {
        float slope1, offset1, slope2, offset2;
        int vertical1, vertical2;
        if (fabsf(bx - ax) < 0.01f) {
            vertical1 = 1;
            slope1 = 0.0f;
            offset1 = ax;
        } else {
            vertical1 = 0;
            slope1 = (by - ay) / (bx - ax);
            // Keep the intercept calculation independent of the rounded slope.
            offset1 = ay - (by - ay) * ax / (bx - ax);
        }
        if (fabsf(dx - cx) < 0.01f) {
            vertical2 = 1;
            slope2 = 0.0f;
            offset2 = cx;
        } else {
            vertical2 = 0;
            slope2 = (dy - cy) / (dx - cx);
            offset2 = cy - (dy - cy) * cx / (dx - cx);
        }

        if (!vertical1 && !vertical2) {
            *outX = (offset2 - offset1) / (slope1 - slope2);
            *outY = (offset2 - offset1) * slope1 / (slope1 - slope2) + offset1;
            return 1;
        }
        if (vertical1 && vertical2) {
            if (fabsf(ax - cx) < 0.001f) {
                *outX = ax;
                *outY = ay;
                return 1;
            }
            return 0;
        }
        if (vertical1) {
            *outX = ax;
            *outY = slope2 * ax + offset2;
            return 1;
        }
        *outX = cx;
        *outY = slope1 * cx + offset1;
        return 1;
    }
    return 0;
}
}
