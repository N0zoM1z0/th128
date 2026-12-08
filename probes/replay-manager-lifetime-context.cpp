// Title demo and replay screens release the manager through the shared helper.
#include "../src/ReplayManagerLifetime.hpp"
#include <new>
extern "C" void __stdcall ReplayManagerLifetimeProbe(th128::ReplayManagerView *a, th128::ReplayManagerView *b)
{
    th128::ReleaseReplayManager(a);
    th128::ReleaseReplayManager(b);
    a->DestroySelf();
    new (b) th128::ReplayManagerView();
}
