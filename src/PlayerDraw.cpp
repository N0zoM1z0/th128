#include "PlayerDraw.hpp"
namespace th128 {
int DrawPlayerState(PlayerUpdateState *player)
{
    if (player->state != 2) {
        player->vms[0].position.x = (float)(player->position.x + 128.0 + 192.0);
        player->vms[0].position.y = (float)(player->position.y + 16.0);
        player->vms[0].position.z = player->position.z;
        player->vms[1].position = player->vms[0].position;
        player->vms[1].Draw(g_AnmManager);
        player->vms[0].Draw(g_AnmManager);
    }
    return 1;
}
int __fastcall PlayerDrawCallback(void *player)
{
    return DrawPlayerState(static_cast<PlayerUpdateState *>(player));
}
}
