#pragma once

#include "GuiLaserWave.hpp"
#include <stddef.h>

namespace th128 {

struct ReplayDataHeader
{
    unsigned char metadata[0x18];
    GlwConfig settings;
    unsigned char tail[0x1C];

    ReplayDataHeader();
};

typedef char ReplayDataHeaderSize[(sizeof(ReplayDataHeader) == 0x70) ? 1 : -1];
typedef char ReplayDataHeaderSettingsOffset[(offsetof(ReplayDataHeader, settings) == 0x18) ? 1 : -1];

} // namespace th128
