#pragma once
#include "TransitionSteps.hpp"
#include "StageInterp.hpp"

namespace th128 {
template <typename T>
struct TransitionProgress : TransitionStep<T> {
    float EvalProgress();
};
}
