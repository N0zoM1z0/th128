#pragma once
#include "OpusWave05.hpp"
namespace th128 {
// Observed stack receiver and RET 4 at 0x00411100. This API view does not
// settle the original member-destructor declaration or class hierarchy.
void __stdcall DestroyDebugMenuOwner(Ow5MenuOwner *owner);
Ow5MenuOwner *CreateDebugMenuOwner();
void __stdcall ReleaseDebugMenuOwner(Ow5MenuOwner *owner);
}
