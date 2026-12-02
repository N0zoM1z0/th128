#include "PbgArchivePaths.hpp"
#include "ZeroCallMedium12.hpp"
#include <string.h>
namespace Pbg {
static inline const char *EntryName(const char *path)
{
    const char *separator = strchr(path, '/');
    return separator != NULL ? separator + 1 : path;
}
static inline unsigned int EntrySize(Archive *archive, const char *name)
{
    ArchiveEntry *entry = archive->entries;
    if (entry != NULL)
    {
        for (int remaining = archive->count; remaining > 0; --remaining, ++entry)
            if (_stricmp(name, entry->name) == 0)
                return entry->size;
    }
    return 0;
}
unsigned char *ReadFromPath(const char *path)
{
    Archive *archive = reinterpret_cast<Archive *>(Zc12FindDatEntry(path));
    if (archive != NULL)
        return (unsigned char *)archive->ReadEntry(EntryName(path), NULL);
    File file;
    file.Open(path, "r");
    return (unsigned char *)file.ReadWhole(file.GetSize());
}
unsigned int GetPathSize(const char *path)
{
    Archive *archive = reinterpret_cast<Archive *>(Zc12FindDatEntry(path));
    if (archive != NULL)
        return EntrySize(archive, EntryName(path));
    File file;
    file.Open(path, "r");
    return file.GetSize();
}
unsigned char ResourceFile::OpenFromPath(const char *filename, const char *)
{
    data = ReadFromPath(filename);
    size = GetPathSize(filename);
    cursor = data;
    return data != NULL;
}
}
