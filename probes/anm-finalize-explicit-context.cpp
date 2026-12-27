// Non-runnable linked context for FinalizeExplicitAnmEntry. The original has
// no surviving caller. Its frame is laid out for doubles without `and esp`,
// which C2 does when the caller aligns itself, so it is called from a loop
// that walks the archive the way FinalizeNextEntry does.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"

int __stdcall FinalizeExplicitAnmEntry(AnmResource *resource, int textureIndex,
    int spriteIndex, int scriptBase, const AnmArchiveEntry *entry);

extern "C" int __stdcall AnmFinalizeExplicitProbe()
{
    AnmResource *resource = g_AnmManager->loadedAnms[0];
    const AnmArchiveEntry *entry = static_cast<const AnmArchiveEntry *>(resource->anmFileHeader);
    int scriptBase = 0;
    int spriteBase = 0;
    int textureIndex = 0;
    for (;;)
    {
        if (FinalizeExplicitAnmEntry(resource, textureIndex, spriteBase, scriptBase, entry) < 0)
            break;
        spriteBase += entry->spriteCount;
        scriptBase += entry->scriptCount;
        ++textureIndex;
        if (entry->nextOffset == 0)
            break;
        entry = reinterpret_cast<const AnmArchiveEntry *>(
            reinterpret_cast<const unsigned char *>(entry) + entry->nextOffset);
    }
    return AnmManager::ProcessPendingAnms();
}
