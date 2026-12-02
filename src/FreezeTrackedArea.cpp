#include "FreezeTrackedArea.hpp"
#include "AnmHelpers.hpp"
namespace th128 {
namespace {
inline void SetAreaTimer(ZunTimer &timer, int value)
{
    timer.Initialize();
    timer.current = value;
    timer.previous = value - 1;
    timer.currentF = (float)value;
}
inline void RemoveNode(BombTrackedNode *node)
{
    if (node->next != 0) node->next->previous = node->previous;
    if (node->previous != 0) node->previous->next = node->next;
    node->next = 0;
    node->previous = 0;
}
inline void InsertAfter(BombTrackedNode *head, BombTrackedNode *node)
{
    if (head->next != 0) {
        node->next = head->next;
        head->next->previous = node;
    }
    head->next = node;
    node->previous = head;
}
}
void FreezeTrackedArea::Initialize(const ZunVec3 *point, float size, int frames)
{
    active = 1;
    position = *point;
    radius = size;
    SetAreaTimer(timer, frames);
    state = 1;
    owner = this;
    next = 0;
    previous = 0;
    InsertIntoLists();
}
void FreezeTrackedArea::Clear()
{
    active = 0;
    SetAreaTimer(timer, 0);
    AnmHelpers::DeleteVmByIdPtr(&primaryVm);
    AnmHelpers::DeleteVmByIdPtr(&secondaryVm);
    RemoveNode(this);
    RemoveNode(&allNode);
}
FreezeTrackedArea *FreezeTrackedAreaManager::Create(const ZunVec3 *point, float size, int frames, int mode)
{
    int attempts = 0;
    FreezeTrackedArea *area;
    do {
        area = &areas[cursor];
        cursor = (cursor + 1) % 4000;
        ++attempts;
    } while (area->active != 0 && attempts < 4000);
    area->kind = mode;
    if (mode == 0) SetAreaTimer(area->phaseTimer, 3);
    else SetAreaTimer(area->phaseTimer, 0);
    area->counter = 0;
    area->Initialize(point, size, frames);
    return area;
}
void FreezeTrackedArea::InsertIntoLists()
{
    FreezeTrackedAreaManager *manager = g_FreezeTrackedAreaManager;
    int x = (int)((position.x + 192.0) / -48.0);
    int y = (int)(position.y / (double)-44.8f);
    BombTrackedNode *cell = &manager->cells[-(x * 10 + y)];
    InsertAfter(cell, this);
    allNode.owner = this;
    InsertAfter(&manager->allAreas, &allNode);
}
}
