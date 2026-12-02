#pragma once

#include "PbgFile.hpp"

namespace Pbg
{
// Resource stream view: the 0x004A4964 table retains the memory-stream
// operations and adds a second two-argument path opener in slot 8.
// Original class/overload names remain provisional.
class ResourceFile : public MemFile
{
public:
    ResourceFile() {}

    unsigned char Open(const char *filename, const char *mode);
    virtual unsigned char OpenFromPath(const char *filename, const char *mode);
};
}
