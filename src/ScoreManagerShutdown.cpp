#include "EhBatchC.hpp"
#include <new>

namespace th128 {

// 0x00443650: destroy and free a score manager, returning the pointer.
EbcScoreMgr *DeleteScoreManager(EbcScoreMgr *manager)
{
    manager->~EbcScoreMgr();
    ::operator delete(manager);
    return manager;
}

void DestroyScoreManager(EbcScoreMgr *manager)
{
    if (manager != NULL)
    {
        manager->~EbcScoreMgr();
        ::operator delete(manager);
    }
}

} // namespace th128
