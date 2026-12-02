#include "FreezeMaskGrid.hpp"
extern "C" void __stdcall FreezeMaskGridProbe(th128::FreezeMaskGrid *grid,
    const ZunVec3 *position, const unsigned int *mask, int height, int width)
{
    grid->AddMask(position, mask, height, width);
    grid->ClearMask(position, mask, height, width);
}
