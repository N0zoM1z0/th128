#include "SoundMgrWave.hpp"
#include <string.h>

namespace th128 {

int SmwSoundMgr::FindTrackIndex(const char *path) {
    char name[128];
    int index = 0;
    const char *part = strrchr(path, '/');
    if (part != NULL || (part = strrchr(path, '\\')) != NULL) {
        strcpy(name, part + 1);
    } else {
        strcpy(name, path);
    }
    SmwTrackInfo *table = trackTable1984;
    while (table[index].name[0] != '\0') {
        if (strcmp(table[index].name, name) == 0) {
            break;
        }
        ++index;
    }
    if (table[index].name[0] != '\0') {
        return index;
    }
    return 0;
}

} // namespace th128
