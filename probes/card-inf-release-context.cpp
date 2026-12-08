// The existing LifecycleWaveA context plus the card owner deletion.
#include "../src/LifecycleWaveA.hpp"
namespace th128 { LwaCardInf *DeleteCardInf(LwaCardInf *card); }
extern "C" int __stdcall LifecycleWaveAProbe(int selector, int arg);
extern "C" int __stdcall CardInfReleaseProbe(th128::LwaCardInf *card, int a)
{
    th128::DeleteCardInf(card);
    return LifecycleWaveAProbe(a, (int)card);
}
