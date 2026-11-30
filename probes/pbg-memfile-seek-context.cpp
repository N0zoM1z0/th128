#include "../src/PbgFile.hpp"

extern "C" int __stdcall PbgMemFileSeekProbe(Pbg::MemFile *file, long offset, unsigned int origin)
{
    return file->Pbg::MemFile::Seek(offset, origin);
}
