#pragma once

#include "DirectSoundStream.hpp"

namespace th128 {

struct BgmPlaySelectedView
{
    unsigned char unknown[0x542C];
    CSoundStream *stream;
    HANDLE notifyEvent;
    int currentTrack;

    int PlaySelected(int track);
};

} // namespace th128
