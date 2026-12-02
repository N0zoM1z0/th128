#include "PbgArchive.hpp"
#include "ZeroCallMedium12.hpp"
#include "PbgArchiveSlots.hpp"
namespace Pbg {
bool OpenArchiveSlot(const char *filename)
{
    Archive *archive = reinterpret_cast<Archive *>(&g_Zc12DatTable[g_Zc12DatCount]);
    if (archive->Open(filename))
    {
        ++g_Zc12DatCount;
        return true;
    }
    return false;
}
}
