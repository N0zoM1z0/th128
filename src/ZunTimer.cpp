#include "ZunTimer.hpp"

#include <string.h>

__declspec(noinline) void ZunTimer::Increment()
{
    int nextCurrent = current;
    float *const speed = gameSpeed;
    previous = nextCurrent;
    if (*speed > (double)0.99f && *speed < 1.01f)
    {
        float nextCurrentF = currentF;
        ++nextCurrent;
        nextCurrentF += 1.0f;
        current = nextCurrent;
        currentF = nextCurrentF;
    }
    else
    {
        const float nextCurrentF = *speed + currentF;
        currentF = nextCurrentF;
        // Keep VC10's CRT conversion path; it applies the runtime rounding mode.
        current = (int)nextCurrentF;
    }
}

__declspec(noinline) void ZunTimer::Reset()
{
    Initialize();
    currentF = 0.0f;
    current = 0;
    previous = -1;
}

int __stdcall ZunTimerModulo(ZunTimer *timer, int divisor)
{
    return timer->current % divisor;
}

bool ZunTimer::operator<(int value) const
{
    return current < value;
}

bool ZunTimer::operator<=(int value) const
{
    return current <= value;
}

bool ZunTimer::operator>=(int value) const
{
    return current >= value;
}

bool ZunTimer::operator==(int value) const
{
    return current == value;
}

bool ZunTimer::operator>(int value) const
{
    return current > value;
}

void ZunTimer::SetCurrent(int value)
{
    Initialize();
    current = value;
    previous = value - 1;
    currentF = (float)value;
}

// The ANM wait path passes a complete timer value by value; the target
// consumes only its integer current field and rebuilds the destination's
// previous/currentF values through the same lazy initialization path.
void ZunTimer::SetCurrent(ZunTimer value)
{
    Initialize();
    current = value.current;
    previous = current - 1;
    currentF = (float)current;
}

void ZunTimer::SetCurrentF(float value)
{
    Initialize();
    current = (int)value;
    currentF = value;
    previous = current - 1;
}

// Advances by `value` scaled by the game speed; the speed is ignored when it
// is within (0.99, 1.01).
void ZunTimer::Add(float value)
{
    previous = current;
    if (*gameSpeed > (double)0.99f && *gameSpeed < 1.01f)
    {
        // Keep both operands binary32; a widened local changes LTCG caller alignment.
        struct FractionalStep { const float &elapsed; const float &increment; };
        const FractionalStep step = { currentF, value };
        const float updated = step.elapsed + step.increment;
        // Publish the binary32 result before converting it to the integer tick.
        memcpy(&currentF, &updated, sizeof(updated));
        current = (int)currentF;
    }
    else
    {
        value *= *gameSpeed;
        value = value + currentF;
        memcpy(&currentF, &value, sizeof(value));
        current = (int)currentF;
    }
}


