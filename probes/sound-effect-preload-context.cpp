#include "GameErrorContext.hpp"
#include "SoundAnmHelpers.hpp"

typedef void (*SfxPreloadRoutine)();

extern "C" SfxPreloadRoutine __stdcall SoundEffectPreloadProbe(GameErrorContext *errors, const char *filename)
{
    errors->Log("%s", filename);
    return th128::SaSfxLoadThread;
}
