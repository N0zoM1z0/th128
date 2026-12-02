#pragma once
#include "CoreMath.hpp"
void __stdcall SetRotatedAnmViewPoint(ZunVec2 *out, float x, float y,
    float sine, float cosine, float centerX, float centerY);
void __stdcall SetRotatedAnmViewPoint(ZunVec3 *out, float x, float y,
    float sine, float cosine, float centerX, float centerY);
