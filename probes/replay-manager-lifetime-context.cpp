// Title demo and replay screens delete the manager after its destructor runs.
#include "../src/ReplayManagerLifetime.hpp"
extern "C" void __stdcall ReplayManagerLifetimeProbe(th128::ReplayManagerView *a, th128::ReplayManagerView *b)
{
    delete a;
    delete b;
}
