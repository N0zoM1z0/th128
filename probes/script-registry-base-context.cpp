#include "../src/ScriptRegistryBase.hpp"
#include <new>
void *g_SptRegistryBaseVtbl;
extern "C" void *__stdcall ScriptRegistryBaseProbe(void *storage)
{
    return new (storage) SptRegistryBase();
}
