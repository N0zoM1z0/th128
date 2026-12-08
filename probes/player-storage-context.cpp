#include "PlayerStorage.hpp"
#include <new>

// A runtime-count VM array keeps AnmVm::AnmVm's standard ECX receiver, as in
// the original where its address reaches the vector constructor iterator.
AnmVm *g_PlayerStorageVms;

extern "C" th128::PlayerStorage *__stdcall PlayerStorageProbe(void *storage)
{
    g_PlayerStorageVms = new AnmVm[*static_cast<int *>(storage)];
    return new (storage) th128::PlayerStorage;
}
