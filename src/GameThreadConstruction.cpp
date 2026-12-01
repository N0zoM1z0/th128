#include "GameThreadFrame.hpp"
#include <string.h>

namespace th128 {

FrameThreadState::FrameThreadState() {
    memset(this, 0, sizeof(*this));
}

} // namespace th128
