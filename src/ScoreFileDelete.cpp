#include "ReplayScoreWave.hpp"

#include <new>
#include <stdlib.h>

namespace th128 {
// 0x00442E40: free both score-file buffers and the file object itself,
// returning the pointer.
RswScoreFile *DeleteScoreFile(RswScoreFile *file)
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
    ::operator delete(file);
    return file;
}
}
