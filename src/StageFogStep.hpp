#pragma once
#include "TransitionProgress.hpp"

namespace th128 {
struct StageFogStep : TransitionProgress<StageFog> {
    StageFog Step();
};
}
