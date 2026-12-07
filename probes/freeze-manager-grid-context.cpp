#include "FreezeManagerGrid.hpp"

using namespace th128;

// Preserve the manager's center-first short-circuit order.
extern "C" FreezeTrackedArea *__stdcall FreezeGridProbe(FreezeTrackedAreaManager *manager,
    unsigned int column, unsigned int row, const ZunVec3 *point, float radius)
{
    FreezeTrackedArea *area;
    if ((area = FindFreezeCellOverlap(manager, column, row, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column - 1, row - 1, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column, row - 1, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column + 1, row - 1, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column - 1, row, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column + 1, row, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column - 1, row + 1, point, radius)) != 0 ||
        (area = FindFreezeCellOverlap(manager, column, row + 1, point, radius)) != 0)
        return area;
    return FindFreezeCellOverlap(manager, column + 1, row + 1, point, radius);
}
