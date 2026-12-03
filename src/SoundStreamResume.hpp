#pragma once

#include "DirectSoundStream.hpp"

namespace th128 {

struct SoundResumeView : CSoundStream
{
    HRESULT ResumePaused();
};

} // namespace th128
