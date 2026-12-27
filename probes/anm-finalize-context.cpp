// Non-runnable linked context for the archive finalizers. The entry reaches
// FinalizeNextEntry through its only live caller, once: C2 decides frame
// alignment from the call graph of reachable functions.
#include "../src/AnmManager.hpp"

extern "C" int __stdcall AnmFinalizeProbe()
{
    return AnmManager::ProcessPendingAnms();
}
