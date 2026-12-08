#pragma once
#include "CoreMath.hpp"

// Out-of-line duplicates of small helpers whose other copies are already
// exact; each survives in the target with no remaining caller.
namespace th128 {
struct TwinPixel8888
{
    unsigned char blue, green, red, alpha;
};

struct TwinInterpVec3
{
    ZunVec3 start;                      // +0x00
    ZunVec3 end;                        // +0x0C
    void SetEnd(const ZunVec3 &value);  // 0x0041F700
    float StartAngle() const;           // 0x0041F780
    float EndAngle() const;             // 0x0041F7A0
    float EndLength() const;            // 0x00440790
};

// Further uncalled copies of the 2D heading helper (atan2 of +4 over +0).
struct TwinHeadingA { ZunVec2 v; float Heading() const; };   // 0x00432DF0
struct TwinHeadingB { ZunVec2 v; float Heading() const; };   // 0x0043E440
struct TwinHeadingC { ZunVec2 v; float Heading() const; };   // 0x004408C0

// Uncalled copies of the heading from this point toward another.
struct TwinPointA { ZunVec2 v; float HeadingTo(const TwinPointA &target) const; };  // 0x0041EF00
struct TwinPointB { ZunVec2 v; float HeadingTo(const TwinPointB &target) const; };  // 0x00440860

struct TwinFloatCell
{
    float value;
    TwinFloatCell &operator=(const TwinFloatCell &other);  // 0x00412F30
};

struct TwinVec2Value
{
    float x;
    float y;

    TwinVec2Value(float x, float y) : x(x), y(y) {}
    TwinVec2Value operator+(const TwinVec2Value &other) const;  // 0x0041EE80
};

void __stdcall TwinNormalizeScaled(ZunVec3 *out, const ZunVec3 *in, float scale); // 0x0041F4B0
float TwinDistanceSq(const ZunVec2 *a, const ZunVec2 *b);                       // 0x0040D0F0
ZunVec2 *__stdcall TwinVec2Sub(ZunVec2 *out, const ZunVec2 *a, const ZunVec2 *b); // 0x0041EE70
void __stdcall TwinAccumulateColor8888(unsigned int *sums, const TwinPixel8888 *pixel,
    unsigned int *count);                                                       // 0x00451970
}
