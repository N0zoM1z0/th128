// Non-runnable compiler context. Independent calls keep the inputs unknown
// while VC10 chooses its private interprocedural calling conventions.
#include "../src/OpusWave18.hpp"

// In the game timers point their speed at more than one float, so the speed
// may alias timer state.
float *g_ProbeTimeScaleAddress = &g_TimeScale;

static int CompareAll(const ZunTimer *a, int x, const ZunTimer *b, int y)
{
    return (*a < x) + (*b < y) + (*a <= x) + (*b <= y) + (*a >= x) + (*b >= y)
        + (*a == x) + (*b == y) + (*a > x) + (*b > y);
}



extern void *g_Ow18Escape[3];

extern "C" int __stdcall OpusWave18Probe(ZunTimer *a, int x, ZunTimer *b, int y)
{
    using namespace th128;
    int (Ow18FadeLaser::*fade)() = &Ow18FadeLaser::TickFade;
    int (Ow18MovingLaser::*stepA)() = &Ow18MovingLaser::MoveStepA;
    int (Ow18MovingLaserB::*stepB)() = &Ow18MovingLaserB::MoveStepB;
    g_Ow18Escape[0] = *(void **)&fade;
    g_Ow18Escape[1] = *(void **)&stepA;
    g_Ow18Escape[2] = *(void **)&stepB;

    a->SetCurrent(x);
    b->SetCurrent(y);
    a->SetCurrentF((float)y);
    b->gameSpeed = &a->currentF;
    a->Add((float)x);
    b->Add(0.5f);
    a->Increment();
    b->Increment();
    b->SetCurrentF((float)x);
    Ow18TimerRewind(a, x);
    Ow18TimerRewind(b, y);
    int r = ((Ow18FadeLaser *)a)->TickFade() + ((Ow18FadeLaser *)b)->TickFade();
    r += ((Ow18MovingLaser *)a)->MoveStepA() + ((Ow18MovingLaserB *)b)->MoveStepB();
    r += ((Ow18Bullet *)a)->AccelStep() + ((Ow18Bullet *)b)->AccelStep();
    r += ((Ow18Bullet *)a)->AccelStepEx() + ((Ow18Bullet *)b)->AccelStepEx();
    return r + ZunTimerModulo(a, x) + ZunTimerModulo(b, y) + CompareAll(a, x, b, y);
}
