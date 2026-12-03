#include "GameErrorContext.hpp"
#include "PbgArchive.hpp"

namespace th128 {
int LoadSupervisorDataArchive();
}

typedef int (*ArchiveLoadRoutine)();

extern "C" ArchiveLoadRoutine __stdcall SupervisorDataArchiveProbe(Pbg::Archive *archive,
    const char *filename, GameErrorContext *errors)
{
    archive->Open(filename);
    errors->Fatal("%s", filename);
    return th128::LoadSupervisorDataArchive;
}
