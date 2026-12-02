#include "AnmQuadAllocation.hpp"
#include "AnmManager.hpp"
#include "AnmVmGeometry.hpp"
void __stdcall UndoAnmQuadAllocation(AnmManager *manager)
{
    --manager->spriteBatchCount;
    manager->spriteVertexBufferBase =
        static_cast<AnmVmEffect10Vertex *>(manager->spriteVertexBufferBase) - 6;
}
