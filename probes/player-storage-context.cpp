#include "PlayerStorage.hpp"
#include <new>

extern "C" th128::PlayerStorage *__stdcall PlayerStorageProbe(void *storage)
{
    return new (storage) th128::PlayerStorage;
}
