#include "EhBatchC.hpp"

namespace th128 {
void DestroyScoreManager(EbcScoreMgr *manager);
}

extern "C" void __stdcall ScoreManagerShutdownProbe(EbcScoreMgr *manager)
{
    th128::DestroyScoreManager(manager);
}
