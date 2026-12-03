#include "PlayerStorage.hpp"
#include <string.h>

namespace th128 {
PlayerStorage *g_PlayerStorage;

PlayerStorage::PlayerStorage()
{
    memset(this, 0, sizeof(*this));
    g_PlayerStorage = this;
}
}
