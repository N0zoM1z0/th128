#include "FileSystem.hpp"
#include "GameErrorContext.hpp"

#include <string.h>

void __stdcall FlushGameErrorLog(const char *path)
{
    if (g_GameErrorContext.cursor == g_GameErrorContext.buffer)
        return;

    g_GameErrorContext.Log("---------------------------------------------------------- \r\n");
    if (g_GameErrorContext.fatal != 0)
        MessageBoxA(NULL, g_GameErrorContext.buffer, "log", MB_ICONERROR);
    const unsigned int size = strlen(g_GameErrorContext.buffer);
    FileSystem::WriteDataToFile(path, g_GameErrorContext.buffer, size);
}
