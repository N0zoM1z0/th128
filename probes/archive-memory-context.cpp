#include "../src/PbgArchive.hpp"

struct ArchiveMemoryInputs
{
    Pbg::Archive *archive;
    const char *filename;
    const char *entry;
    void *destination;
};

extern "C" int __stdcall ArchiveMemoryProbe(int operation, const ArchiveMemoryInputs *input)
{
    if (operation == 0)
    {
        return input->archive->OpenMemory(input->filename);
    }
    if (operation == 1)
    {
        return input->archive->Open(input->filename);
    }
    return (int)input->archive->ReadEntry(input->entry, input->destination);
}
