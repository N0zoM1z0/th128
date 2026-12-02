#include "DebugMenuLifecycle.hpp"
#include "CleanBatchD.hpp"
#include <string.h>
namespace th128 {
DebugMenuLifecycle::DebugMenuLifecycle()
{
    memset(this, 0, sizeof(*this));
    flags |= 2u;
    g_DebugMenuLifecycle = this;
}
DebugMenuLifecycle *CreateDebugMenuOwner()
{
    DebugMenuLifecycle *owner = new DebugMenuLifecycle();
    if (CbdReg411040(reinterpret_cast<CbdChainOwner *>(owner)) != 0) {
        delete owner;
        return 0;
    }
    return owner;
}
void __stdcall ReleaseDebugMenuOwner(DebugMenuLifecycle *owner)
{
    delete owner;
}
}
