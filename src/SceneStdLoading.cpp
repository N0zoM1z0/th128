#include "SceneFlash.hpp"
#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include <stdlib.h>
#include <string.h>

namespace {
struct SceneStdHeader {
    short instanceCount;
    short vmCount;
    int commandsOffset;
    int objectsOffset;
    int unknown0C;
};
}

namespace th128 {
extern char g_SceneStdPath[256];
int SceneFlashOwner::LoadStd(const char *path) {
    if (rawStageData == NULL) {
        g_SceneStdPath[0] = 0;
        strcat(g_SceneStdPath, path);
        rawStageData = FileSystem::OpenPath(g_SceneStdPath, &rawStageDataSize, 0);
        if (rawStageData == NULL)
            return -1;
    }
    stageData = static_cast<unsigned char *>(malloc(rawStageDataSize));
    memcpy(stageData, rawStageData, rawStageDataSize);
    stageResource = AnmManager::PreloadAnm((resourceFlags & 1) + 3,
                                          reinterpret_cast<const char *>(stageData + 0x10));
    if (stageResource == NULL) {
        g_GameErrorContext.Log("\x83X\x83" "e\x81[\x83W\x83" "f\x81[\x83^\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81" "B\x83" "f\x81[\x83^\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    SceneStdHeader *header = reinterpret_cast<SceneStdHeader *>(stageData);
    stageInstances = reinterpret_cast<unsigned int *>(stageData + 0x90);
    stageCommands = stageData + header->commandsOffset;
    stageObjects = stageData + header->objectsOffset;
    for (int i = 0; i < reinterpret_cast<SceneStdHeader *>(stageData)->instanceCount; ++i)
        stageInstances[i] += reinterpret_cast<unsigned int>(stageData);
    backgroundData = malloc(reinterpret_cast<SceneStdHeader *>(stageData)->vmCount * sizeof(AnmVm));
    return 0;
}
}
