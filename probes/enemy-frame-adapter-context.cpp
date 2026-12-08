// The enemy frame context plus the owner adapter reached through a member
// pointer, which keeps its standard ECX receiver.
#include "../src/EnemyFrameAdapter.hpp"
extern "C" int __stdcall EnemyFrameProbe(th128::EnemyFrameData *data);
typedef int (th128::EnemyFrameOwner::*EnemyFrameOwnerFn)();
EnemyFrameOwnerFn g_EnemyFrameOwnerUpdate = &th128::EnemyFrameOwner::UpdateFrame;
extern "C" int __stdcall EnemyFrameAdapterProbe(th128::EnemyFrameOwner *owner)
{
    return (owner->*g_EnemyFrameOwnerUpdate)() + EnemyFrameProbe(&owner->data);
}
