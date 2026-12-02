#pragma once

struct NormalizedVector3
{
    float x, y, z;
};

void __stdcall NormalizeScaledVector(NormalizedVector3 *out,
    const NormalizedVector3 *in, float scale);
