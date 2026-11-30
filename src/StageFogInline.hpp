#pragma once
#include "StageInterp.hpp"

inline StageFog::StageFog(float p0, float p1, float pr, float pg, float pb, float pa)
{
    f0 = p0;
    f1 = p1;
    r = pr;
    g = pg;
    b = pb;
    a = pa;
    PackRgba();
}

inline StageFog StageFog::operator-(const StageFog &rhs) const
{
    StageFog res;
    res.f0 = f0 - rhs.f0;
    res.f1 = f1 - rhs.f1;
    res.r = r - rhs.r;
    res.g = g - rhs.g;
    res.b = b - rhs.b;
    res.a = a - rhs.a;
    res.PackRgba();
    return res;
}

inline StageFog StageFog::operator*(float s) const
{
    StageFog res;
    res.f0 = f0 * s;
    res.f1 = f1 * s;
    res.r = r * s;
    res.g = g * s;
    res.b = b * s;
    res.a = a * s;
    res.PackRgba();
    return res;
}

inline StageFog StageFog::operator+(const StageFog &rhs) const
{
    StageFog res;
    res.f0 = f0 + rhs.f0;
    res.f1 = f1 + rhs.f1;
    res.r = r + rhs.r;
    res.g = g + rhs.g;
    res.b = b + rhs.b;
    res.a = a + rhs.a;
    res.PackRgba();
    return res;
}
