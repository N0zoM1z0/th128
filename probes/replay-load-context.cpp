#include <new>
#pragma comment(linker, "/alternatename:?RswLoadFile@th128@@YGPAXPBDPAKH@Z=?OpenPath@FileSystem@@YGPAEPBDPAHH@Z")

#include "ReplayInitBatch.hpp"
#include "ReplayScoreWave.hpp"
#include "FileSystem.hpp"
#include "BlockCipher.hpp"
#include "PbgArchive.hpp"
#include "Supervisor.hpp"

RibGameState g_RibGameState;
Supervisor g_Supervisor;
Pbg::Archive g_MainArchive;
HANDLE g_StreamFileHandle = INVALID_HANDLE_VALUE;
char th128::g_RswAppDataDir[0x1000];
char th128::g_RswGameDir[0x1000];

struct ReplayLoadInputs {
    const char *filename;
    const char *appDirectory;
    const char *gameDirectory;
    unsigned char *data;
    unsigned char *destination;
    int *fileSize;
    int size;
    unsigned int outputSize;
    unsigned char key;
    unsigned char step;
    int block;
    int limit;
    unsigned int gameFlags;
    unsigned int supervisorFlags;
    int external;
};

extern "C" int __stdcall ReplayLoadProbe(int operation, RibReplayMgr *manager,
    const ReplayLoadInputs *input) {
    g_Supervisor.flags = input->supervisorFlags;
    if (operation == 0) {
        g_RibGameState.flags = input->gameFlags;
        strcpy(th128::g_RswAppDataDir, input->appDirectory);
        strcpy(th128::g_RswGameDir, input->gameDirectory);
        return manager->LoadReplay(input->filename);
    }
    if (operation == 1)
        return (int)DecryptBlocks(input->data, input->size, input->key,
            input->step, input->block, input->limit);
    if (operation == 2)
        return (int)Pbg::DecompressLzss(input->data, input->size,
            input->destination, input->outputSize);
    if (operation == 3)
        return FileSystem::FileExists(input->filename);
    if (operation == 4)
        return FileSystem::OpenReadStream(input->filename);
    if (operation == 5)
        return (int)FileSystem::ReadStream(input->outputSize);
    if (operation == 6)
        return FileSystem::CloseStream();
    if (operation == 8)
        return (int)new (manager) th128::RswScoreFile();
    return (int)FileSystem::OpenPath(input->filename, input->fileSize, input->external);
}
