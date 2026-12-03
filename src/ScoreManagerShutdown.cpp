#include "EhBatchC.hpp"
#include <new>

namespace th128 {

void DestroyScoreManager(EbcScoreMgr *manager)
{
    if (manager != NULL)
    {
        manager->~EbcScoreMgr();
        ::operator delete(manager);
    }
}

} // namespace th128
