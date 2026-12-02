#include "../src/AnmQuadAllocation.hpp"
#include "AnmManager.hpp"
extern "C" int __stdcall AnmQuadAllocationProbe(AnmManager *manager)
{
    UndoAnmQuadAllocation(manager);
    return manager->spriteBatchCount;
}
