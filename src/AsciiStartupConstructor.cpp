#include "AsciiStartup.hpp"
#include <string.h>

namespace th128 {
AsciiStartup::AsciiStartup()
{
    memset(this, 0, sizeof(*this));
    flags |= 2u;
    scaleX = 1.0f;
    scaleY = 1.0f;
    g_AsciiStartup = this;
    color = -1;
    unknown1C864 = 0;
    fontId = 9;
    unknown1C878 = 1;
    unknown1C87C = 1;
}

}
