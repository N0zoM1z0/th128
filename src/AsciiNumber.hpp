#pragma once

#include "AsciiInf.hpp"

namespace th128 {

// Additional text-queue API view, with the same state layout as AsciiInf.
struct AsciiNumberText : AsciiInf {
    AsciiTextId CreateCommaNumber(int value, const ZunVec3 *position);
};

} // namespace th128
