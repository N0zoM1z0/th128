#pragma once

struct ZunVec3;

namespace th128 {
struct FreezeTrackedArea;
struct FreezeTrackedAreaManager;

// Bounds-checked lookup of the first eligible overlap in a single grid cell.
FreezeTrackedArea *__stdcall FindFreezeCellOverlap(FreezeTrackedAreaManager *manager,
    unsigned int column, unsigned int row, const ZunVec3 *point, float radius);
}
