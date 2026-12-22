#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "Chain.hpp"
#include "EclResource.hpp"
#include "GameErrorContext.hpp"
#include "Supervisor.hpp"

#include <string.h>

namespace {
// Head of an include block: a tag, a count and that many file names.
struct EclIncludeList {
    unsigned int magic;
    unsigned int count;
};

// The enemy manager keeps the preloaded animation files.
struct EnemyAnmOwner {
    unsigned char unknown00[0x84];
    AnmResource *anms[1];                       // +0x84
};

__forceinline AnmResource *PreloadAnm(int slot, const char *name)
{
    AnmResource *anm;
    AnmManager *const manager = g_AnmManager;
    if (manager->loadedAnms[slot] != 0) {
        ChainDebugLog("::preloadAnim already : %s\n", name);
        anm = manager->loadedAnms[slot];
    } else {
        anm = manager->LoadAnm(slot, name);
        if (anm != 0) {
            anm->finalizeCursor = 1;
            do {
                if (g_Supervisor.flags & 0x180)
                    break;
                Sleep(1);
            } while (anm->finalizeCursor != 0);
            ChainDebugLog("::preloadAnimEnd : %s\n", name);
        }
    }
    return anm;
}
}

extern EnemyAnmOwner *g_EnemyAnmOwner;          // 0x004B8948

// 0x004154B0
int EclResourceInf::LoadIncludes(void *includes)
{
    if (static_cast<EclIncludeList *>(includes)->magic != 0x4D494E41)              // 'ANIM'
        return 0;
    const char *name = static_cast<const char *>(includes) + sizeof(EclIncludeList);
    for (unsigned int i = 0; i < static_cast<EclIncludeList *>(includes)->count; ++i) {
        AnmResource *anm = PreloadAnm(i + 8, name);
        g_EnemyAnmOwner->anms[i] = anm;
        if (anm == 0) {
            g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
            return -1;
        }
        name += strlen(name) + 1;
    }
    if ((name - static_cast<const char *>(includes)) % 4 != 0)
        name += 4 - (name - static_cast<const char *>(includes)) % 4;
    const EclIncludeList *scripts = reinterpret_cast<const EclIncludeList *>(name);
    if (scripts->magic == 0x494C4345) {         // 'ECLI'
        name += sizeof(EclIncludeList);
        for (unsigned int i = 0; i < scripts->count; ++i) {
            LoadFile(name);
            name += strlen(name) + 1;
        }
    }
    return 0;
}
