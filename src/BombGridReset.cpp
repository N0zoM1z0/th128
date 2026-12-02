#include "BombGridReset.hpp"
int ResetBombTrackedObjects()
{
    int count = 0;
    BombTrackedCell *row = &g_BombTrackedGrid->cells[0];
    for (int group = 8; group != 0; --group)
    {
        BombTrackedCell *cell = row;
        for (int column = 10; column != 0; --column)
        {
            for (BombTrackedNode *node = cell->head; node != 0; node = node->next)
            {
                BombTrackedObject *object = static_cast<BombTrackedObject *>(node);
                int delay = (int)g_BombResetRng.GetU32() % 5;
                object->timer.Initialize();
                object->timer.current = delay;
                object->timer.previous = delay - 1;
                object->timer.currentF = (float)delay;
                if (object->kind == 0)
                {
                    float radius = (float)((double)object->radius * (double)3.8f);
                    g_BombItemEmitter->Emit(&object->position, radius, 0.0f, 1, 70, 1);
                }
                ++count;
            }
            ++cell;
        }
        row = cell;
    }
    return count;
}
