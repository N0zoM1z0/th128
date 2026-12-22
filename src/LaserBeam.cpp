#include "LaserBeam.hpp"

namespace th128 {
typedef char LaserBeamBody[(offsetof(LaserBeamSpawn, body) == 0x914) ? 1 : -1];
typedef char LaserBeamLengths[(offsetof(LaserBeamSpawn, lengths) == 0xE00) ? 1 : -1];

int LaserBeamSpawn::Spawn(const LaserBeamParams *input)
{
    params = *input;
    length = params.length;
    angle = params.angle;
    state = 3;
    type = 3;
    position = params.position;
    field5BC = params.field2C;
    field80 = params.field28;
    for (int column = 0; column < 64; ++column)
        for (int vertex = 0; vertex < 8; ++vertex)
            lengths[column][vertex] = length;
    widthScale = 1.0f;
    scroll = 0.0f;
    AnmVm &vm = body;
    vm.ResetForReuse();
    vm.flags = (vm.flags & ~0xC0U) | 0x20U;
    return 0;
}
}
