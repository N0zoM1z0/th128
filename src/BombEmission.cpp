#include "BombGridReset.hpp"
#include <string.h>
BombEmission *BombItemEmitter::Emit(const ZunVec3 *position, float radius,
    float angle, int time, int kind, int flags)
{
    BombEmission *emission = &emissions[cursor];
    cursor = (cursor + 1) % 2000;
    for (int attempts = 0; attempts < 2000; ++attempts)
    {
        if ((emission->flags & 1u) == 0)
        {
            memset(emission, 0, sizeof(*emission));
            emission->flags |= 3;
            memset(&emission->motion, 0, sizeof(emission->motion));
            emission->motion.position = *position;
            emission->radius = radius;
            emission->angle = angle;
            emission->timer.Initialize();
            emission->timer.current = time;
            emission->timer.currentF = (float)time;
            emission->timer.previous = time - 1;
            emission->counter = 0;
            emission->kind = kind;
            emission->limit = 999999;
            emission->mode = 4;
            emission->parameter = flags;
            return emission;
        }
        if (cursor == 0)
            emission = emissions;
        else
            ++emission;
        cursor = (cursor + 1) % 2000;
    }
    return emission;
}
