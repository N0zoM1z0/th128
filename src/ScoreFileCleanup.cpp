#include "ReplayScoreWave.hpp"
#include <stdlib.h>

namespace th128 {

void ReleaseScoreFileBuffers(RswScoreFile *file)
{
    if (file->rawBuf0 != NULL)
    {
        free(file->rawBuf0);
        file->rawBuf0 = NULL;
    }
    if (file->unpackedBuf4 != NULL)
    {
        free(file->unpackedBuf4);
        file->unpackedBuf4 = NULL;
    }
}

} // namespace th128
