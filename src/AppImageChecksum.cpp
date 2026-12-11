#include "AppImageChecksum.hpp"
#include "FileSystem.hpp"
#include "Win32SysWave.hpp"

#include <stdlib.h>

namespace th128 {

extern unsigned int g_AppImageChecksum; // 0x004D3800
extern int g_AppImageFileSize;           // 0x004D3804

int ReadAppImageChecksum()
{
    char path[MAX_PATH + 1];
    if (GetModuleFileNameA(0, path, sizeof(path)) != 0) {
        int size;
        unsigned int sum = 0;
        unsigned int *data = reinterpret_cast<unsigned int *>(FileSystem::OpenPath(path, &size, 1));
        if (data != 0) {
            // Do not include the last complete DWORD of the on-disk image.
            const int count = size / 4 - 1;
            const unsigned int *word = data;
            for (int i = 0; i < count; ++i)
                sum += *word++;

            WswLog("main sum %d\r\n", static_cast<int>(sum));
            free(data);
            g_AppImageChecksum = sum;
            g_AppImageFileSize = size;
            return static_cast<int>(sum);
        }
    }
    return -1;
}

} // namespace th128
