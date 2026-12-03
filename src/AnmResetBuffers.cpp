#include "AnmDraw.hpp"
#include "AnmManager.hpp"

namespace
{
    struct AnmPrimitiveVertex
    {
        float x, y, z, reciprocalW;
        unsigned int color;
    };

    // The two vertex stores and their counters/cursors are one manager
    // region. Sizes follow the observed reset bases and cursor offsets.
    struct AnmDrawBuffers
    {
        unsigned char unknown000[0x4E96EC];
        int spriteCount;
        AnmVmEffect10Vertex spriteVertices[0x20000];
        AnmVmEffect10Vertex *spriteCursor;
        AnmVmEffect10Vertex *spriteStart;
        int primitiveCount;
        AnmPrimitiveVertex primitiveVertices[0x4000];
        AnmPrimitiveVertex *primitiveCursor;
        AnmPrimitiveVertex *primitiveStart;
    };
}

void __stdcall AnmDrawLeaf::ResetBuffers()
{
    AnmDrawBuffers *buffers = reinterpret_cast<AnmDrawBuffers *>(g_AnmManager);
    buffers->spriteCount = 0;
    buffers->spriteStart = buffers->spriteCursor = buffers->spriteVertices;
    buffers->primitiveCount = 0;
    buffers->primitiveStart = buffers->primitiveCursor = buffers->primitiveVertices;
}
