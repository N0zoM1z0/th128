#include "../src/BulletFrame.hpp"
#include "../src/BulletPoolFrame.hpp"
#include "../src/CardIceHelpers.hpp"
#include "../src/ZeroCallMedium11.hpp"

// Other game code calls these shared helpers with different arguments. Each
// caller makes one call, as in the game, so VC10 keeps the general ABI.
static __declspec(noinline) void InterruptProbe(CardAnmVmMini *vm, short interrupt)
{
    vm->SetInterrupt(interrupt);
}

static __declspec(noinline) void MotionTimerProbe(Zc11BulletObj *vm, int frames, unsigned char mode,
    const Zc11Float3 *from, const Zc11Float3 *to)
{
    Zc11InitBulletTimer(vm, frames, mode, from, to);
}

static __declspec(noinline) int AnimationProbe(AnmVm *vm)
{
    return vm->Update();
}

extern "C" int __stdcall BulletUpdateProbe(th128::BulletPoolFrame *pool, AnmVm *vm, int value,
    const Zc11Float3 *from, const Zc11Float3 *to, ChainCallback *calcCallback)
{
    *calcCallback = th128::Ow22BulletCalc;
    InterruptProbe(reinterpret_cast<CardAnmVmMini *>(vm), (short)value);
    MotionTimerProbe(reinterpret_cast<Zc11BulletObj *>(vm), value, (unsigned char)(value >> 8), from, to);
    return pool->Update() + AnimationProbe(vm);
}
