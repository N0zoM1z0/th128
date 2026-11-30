#include "TransitionProgress.hpp"

namespace th128 {
template <typename T>
float TransitionProgress<T>::EvalProgress() {
    float progress = this->timer.currentF / (float)this->duration;
    unsigned int easingMode = (unsigned int)this->mode - 1u;
    return (easingMode <= 15u) ? TransitionEase(easingMode, progress) : progress;
}
template struct TransitionProgress<IbVec3>;
template struct TransitionProgress<IbVec2>;
template struct TransitionProgress<float>;
template struct TransitionProgress<StageFog>;
}
