#include "PbgArchive.hpp"
#include "ZeroCallMedium12.hpp"
#include <string.h>
#include "../src/PbgArchiveSlots.hpp"
extern "C" int __stdcall ArchiveSlotProbe(const char *filename, int count, const Zc12DatEntry *archives, Pbg::Archive *archive, void *destination)
{
    g_Zc12DatCount = count;
    memcpy(g_Zc12DatTable, archives, sizeof(g_Zc12DatTable));
    if (destination != NULL) return (int)archive->ReadEntry(filename, destination);
    return Pbg::OpenArchiveSlot(filename);
}
