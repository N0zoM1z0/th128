#pragma once
#include "PbgArchive.hpp"
#include "PbgResourceFile.hpp"
namespace Pbg {
unsigned char *ReadFromPath(const char *path);
unsigned int GetPathSize(const char *path);
}
