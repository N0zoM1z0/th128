#pragma once
#include "EnemyFrame.hpp"

namespace th128 {
// Complete-enemy view whose embedded frame data starts at +0x11C8.
struct EnemyFrameOwner {
    unsigned char vmBase[0x11C8];
    EnemyFrameData data;                // +0x11C8
    int UpdateFrame();                  // 0x00416020
};
}
