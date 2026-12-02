#include "DebugMenuAllocation.hpp"
#include "CleanBatchD.hpp"
#include <new>
namespace th128 {
namespace {
inline void DestroyAndFreeMenu(Ow5MenuOwner *owner)
{
    if (owner != 0) {
        DestroyDebugMenuOwner(owner);
        ::operator delete(owner);
    }
}
}
Ow5MenuOwner *CreateDebugMenuOwner()
{
    Ow5MenuOwner *owner = new Ow5MenuOwner();
    if (CbdReg411040(reinterpret_cast<CbdChainOwner *>(owner)) != 0) {
        DestroyAndFreeMenu(owner);
        return 0;
    }
    return owner;
}
void __stdcall ReleaseDebugMenuOwner(Ow5MenuOwner *owner)
{
    DestroyAndFreeMenu(owner);
}
}
