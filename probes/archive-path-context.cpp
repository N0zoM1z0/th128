#include "../src/PbgArchivePaths.hpp"
#include "../src/ZeroCallMedium12.hpp"
#include <new>
#include <string.h>
struct ArchivePathInputs {
    const char *filename;
    const char *entry;
    Pbg::Archive *archive;
    Pbg::ResourceFile *stream;
    void *destination;
    const Zc12DatEntry *archives;
    int count;
};
extern "C" int __stdcall ArchivePathProbe(int operation, const ArchivePathInputs *input)
{
    g_Zc12DatCount = input->count;
    memcpy(g_Zc12DatTable, input->archives, sizeof(g_Zc12DatTable));
    if (operation == 0) return (int)Pbg::ReadFromPath(input->filename);
    if (operation == 1) return Pbg::GetPathSize(input->filename);
    if (operation == 2) return (int)input->archive->ReadEntry(input->entry, input->destination);
    if (operation == 3) return (int)Zc12FindDatEntry(input->filename);
    if (operation == 4) return (int)new (input->stream) Pbg::ResourceFile();
    return input->archive->OpenMemory(input->filename);
}
