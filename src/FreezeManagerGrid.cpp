#include "FreezeManagerGrid.hpp"
#include "FreezeTrackedArea.hpp"

namespace th128 {
namespace {

inline bool CirclesOverlap(float x, float y, float areaRadius, float px, float py, float radius)
{
    return (py - y) * (py - y) + (px - x) * (px - x) <=
           (areaRadius + radius) * (areaRadius + radius);
}

} // namespace

FreezeTrackedArea *__stdcall FindFreezeCellOverlap(FreezeTrackedAreaManager *manager,
    unsigned int column, unsigned int row, const ZunVec3 *point, float radius)
{
    if (column > 7 || row > 9)
        return 0;

    BombTrackedNode *node = manager->cells[column * 10 + row].next;
    while (node != 0) {
        FreezeTrackedArea *area = static_cast<FreezeTrackedArea *>(node);
        BombTrackedNode *next = node->next;
        if (area->phaseTimer.current <= 0 && area->timer.current > 5) {
            if (CirclesOverlap(area->position.x, area->position.y, area->radius,
                               point->x, point->y, radius))
                return area;
        }
        node = next;
    }
    return 0;
}

} // namespace th128
