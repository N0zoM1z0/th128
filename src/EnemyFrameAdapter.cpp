#include "EnemyFrameAdapter.hpp"

namespace th128 {
// 0x00416020: member adapter forwarding to the embedded frame data.
int EnemyFrameOwner::UpdateFrame()
{
    return data.Update();
}
}
