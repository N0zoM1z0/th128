#include "../src/PbgResourceFile.hpp"
#include <new>
extern "C" int __stdcall ResourceFileProbe(int operation, Pbg::ResourceFile *file, const char *name, const char *mode) {
    if (operation == 1) return (int)new (file) Pbg::ResourceFile();
    return file->Open(name, mode);
}
