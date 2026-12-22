// The include slot is reached only through the registry's vtable.
#include "../src/EclResource.hpp"
struct EnemyAnmOwner;
EnemyAnmOwner *g_EnemyAnmOwner;

extern "C" int __stdcall EclResourceIncludesProbe(void *file)
{
    SptResourceInf *registry = new EclResourceInf;
    return registry->Load(file);
}
