#include "ReplayInitBatch.hpp"
#include "OpusWave05.hpp"
#include "PlayerReplayHelpers.hpp"

int __fastcall RibDraw(void *arg)
{
    if (g_PrGameThread != NULL && (g_PrGameThread->flags60 & 4U) != 0)
        return 1;
    return static_cast<th128::Ow5ReplayManager *>(arg)->DrawSlowRate();
}
