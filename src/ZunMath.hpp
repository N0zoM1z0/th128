#pragma once

struct ZunVec3
{
    float x;
    float y;
    float z;

    ZunVec3 &operator+=(const ZunVec3 &other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    // Polar transform over x87 FSINCOS, which VC10 cannot emit from C++.
    // Defined in LaserPoint.cpp with the __asm block that AGENTS.md
    // approves for this instruction; 0x00432E20 is exact.
    void SetPolarXY(float angle, float radius);
};
