#include "AsciiNumber.hpp"
#include <stdio.h>

namespace th128 {

AsciiTextId AsciiNumberText::CreateCommaNumber(int value, const ZunVec3 *position) {
    char buffer[256];
    AsciiInf *ascii = this;
    if (value < 1000) {
        sprintf(buffer, "%d", value);
    } else if (value < 1000000) {
        sprintf(buffer, "%d,%.3d", value / 1000, value % 1000);
    } else if (value < 1000000000) {
        sprintf(buffer, "%d,%.3d,%.3d", value / 1000000 % 1000, value / 1000 % 1000, value % 1000);
    } else {
        sprintf(buffer, "%d,%.3d,%.3d,%.3d", value / 1000000000 % 1000,
            value / 1000000 % 1000, value / 1000 % 1000, value % 1000);
    }
    return ascii->CreateText(position, buffer);
}

} // namespace th128
