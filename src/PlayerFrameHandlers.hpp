#pragma once

namespace th128 {
struct PlayerUpdateState;

int __stdcall UpdatePlayerActiveSystem(PlayerUpdateState *player);
int __stdcall UpdatePlayerSharedSystem(PlayerUpdateState *player);
}
