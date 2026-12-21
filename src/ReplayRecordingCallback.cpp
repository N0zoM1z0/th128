#include "ReplayInitBatch.hpp"

int __fastcall RibCalc0(void *arg)
{
    return static_cast<RibReplayMgr *>(arg)->RecordFrame();
}
