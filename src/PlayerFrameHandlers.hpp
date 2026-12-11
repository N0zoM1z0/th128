#pragma once

namespace th128 {
struct PlayerUpdateState;

int __stdcall UpdatePlayerActiveSystem(PlayerUpdateState *player);
void __stdcall UpdatePlayerSharedSystem(PlayerUpdateState *player);
}
