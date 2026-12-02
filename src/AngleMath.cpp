#include "AngleMath.hpp"

namespace
{
// The target stores binary32 pi/two-pi widened to double at these addresses.
const double kPi = (double)3.1415927f;
const double kTwoPi = (double)6.2831855f;
}

float __stdcall NormalizeAngle(float angle)
{
    int corrections = 0;
    while (angle > kPi)
    {
        angle = static_cast<float>(angle - kTwoPi);
        if (corrections++ > 32)
        {
            break;
        }
    }
    // The target lower bound is -float(pi) widened to double, not -kPi.
    while (angle < -3.1415927410125732421875)
    {
        angle = static_cast<float>(angle + kTwoPi);
        if (corrections++ > 32)
        {
            break;
        }
    }
    return angle;
}

float __stdcall AddAngles(float angle, float offset)
{
    // Keep the initial sum in the x87 register. The target only rounds it
    // through the float parameter slot when a wraparound adjustment occurs.
    float value = angle;
    value += offset;
    int corrections = 0;
    while (value > kPi)
    {
        value = (float)(value - kTwoPi);
        if (corrections++ > 32)
        {
            break;
        }
    }
    // Match the same float-rounded lower bound in the angle-add helper.
    while (value < -3.1415927410125732421875)
    {
        value = (float)(value + kTwoPi);
        if (corrections++ > 32)
        {
            break;
        }
    }
    return value;
}


float __stdcall ShortestAngleDifference(float target, float current)
{
    const double difference = (double)target - (double)current;
    if (kPi < difference)
    {
        return (float)((double)target - ((double)current + kTwoPi));
    }
    if (kPi < (double)current - (double)target)
    {
        return (float)((double)target - ((double)current - kTwoPi));
    }
    return (float)difference;
}
