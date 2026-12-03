#pragma once

#include "PlayerStageReset.hpp"

namespace th128 {
struct PlayerOptionVmView : PlayerStageResetState {
    AnmId GetOptionPrimaryVm(int index) const;
};
}
