#pragma once
#include "PlayerUpdate.hpp"

namespace th128 {

// The initializer fills four fixed-point speeds; the movement owner fills the
// current delta, last nonzero-direction delta, and truncated fixed-point step.
struct PlayerMovementData {
    int straightSpeed, focusedSpeed, diagonalSpeed, focusedDiagonalSpeed;
    ZunVec3 delta, direction;
    PlayerOptionFixedPosition step;
};
static_assert(offsetof(PlayerUpdateState, unknownEE0) == 0xEE0 &&
    offsetof(PlayerMovementData, delta) == 0x10 &&
    offsetof(PlayerMovementData, direction) == 0x1C &&
    offsetof(PlayerMovementData, step) == 0x28, "player movement view");

inline PlayerMovementData &PlayerMovement(PlayerUpdateState &player) {
    return *reinterpret_cast<PlayerMovementData *>(player.unknownEE0);
}

inline int &PlayerOptionBlendPercent(PlayerUpdateState &player) {
    return *reinterpret_cast<int *>(player.unknown4385C + (0x438D4 - 0x4385C));
}

} // namespace th128
