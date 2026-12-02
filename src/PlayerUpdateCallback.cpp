#include "PlayerUpdate.hpp"
namespace th128 {
int __fastcall PlayerUpdateCallback(void *player)
{
    return UpdatePlayerState(static_cast<PlayerUpdateState *>(player));
}
}
