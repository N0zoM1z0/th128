#include "EnemyFrame.hpp"

// The motion/application path used by the enemy extension's polar opcodes.
extern "C" void __stdcall EnemyMotionComposeProbe(th128::EnemyFrameData *data, bool relative)
{
    CoreMotionState &motion = relative ? data->relative : data->absolute;
    motion.ApplyPosition();
    data->ComposePosition();
}
