#include "AnmDraw.hpp"

extern "C" void (__stdcall * __stdcall AnmResetBuffersProbe())()
{
    return AnmDrawLeaf::ResetBuffers;
}
