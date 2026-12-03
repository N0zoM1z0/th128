#include "FileSystem.hpp"
#include "GameErrorContext.hpp"

void __stdcall FlushGameErrorLog(const char *path);

extern "C" void __stdcall FlushGameErrorLogProbe(const char *path, GameErrorContext *errors,
    const void *data, unsigned int size)
{
    errors->Log("%s", path);
    FileSystem::WriteDataToFile(path, data, size);
    FlushGameErrorLog(path);
}
