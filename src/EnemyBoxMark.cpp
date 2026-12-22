#include "EnemyMgrMathHelpers.hpp"

namespace th128 {
namespace {
__forceinline void MakeBox(const float &x, const float &y, const float &width,
    const float &height, float &left, float &top, float &right, float &bottom)
{
    const float halfWidth = (float)(width * 0.5);
    const float halfHeight = (float)(height * 0.5);
    left = x - halfWidth;
    top = y - halfHeight;
    right = x + halfWidth;
    bottom = y + halfHeight;
}
}

// 0x0041E600: mark and count the enemies whose boxes overlap a rectangle.
int __stdcall MarkEnemiesInBox(const EmVec2 *center, const EmVec2 *size, EmEnemyMgr *manager)
{
    float left, top, right, bottom;
    MakeBox(center->x, center->y, size->x, size->y, left, top, right, bottom);
    int count = 0;
    for (EmListNode *node = manager->headB8; node != 0;) {
        unsigned char *const enemy = reinterpret_cast<unsigned char *>(node->owner);
        node = node->next;
        unsigned int &flags = reinterpret_cast<EmEnemyObj *>(enemy)->flags50AC;
        const unsigned int current = flags;
        if (((current & 0xA0) != 0 || (current & 0x1802400) != 0) && (current & 0x100) == 0)
            continue;
        const EmVec2 &position = reinterpret_cast<EmEnemyObj *>(enemy)->pos;
        float boxLeft, boxTop, boxRight, boxBottom;
        MakeBox(position.x, position.y, *reinterpret_cast<float *>(enemy + 0x4FE8),
            *reinterpret_cast<float *>(enemy + 0x4FEC), boxLeft, boxTop, boxRight, boxBottom);
        if (boxRight < left || boxLeft > right || boxBottom < top || boxTop > bottom)
            continue;
        flags = current | 0x4000000;
        ++count;
    }
    return count;
}
}
