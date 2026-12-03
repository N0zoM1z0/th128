#include "ReplayScoreWave.hpp"

namespace th128 {
void ReleaseScoreFileBuffers(RswScoreFile *file);
}

extern "C" void __stdcall ScoreFileCleanupProbe(th128::RswScoreFile *file)
{
    th128::ReleaseScoreFileBuffers(file);
}
