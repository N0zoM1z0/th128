#include "EhBatchC.hpp"

namespace th128 {
void DestroyScoreManager(EbcScoreMgr *manager);
EbcScoreMgr *DeleteScoreManager(EbcScoreMgr *manager);
}

extern "C" void __stdcall ScoreManagerShutdownProbe(EbcScoreMgr *manager)
{
    th128::DeleteScoreManager(manager + 1);
    th128::DestroyScoreManager(manager);
}
