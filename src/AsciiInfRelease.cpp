#include "AsciiInfRelease.hpp"
#include "EhBatchC.hpp"

namespace th128 {
void ReleaseAsciiInf()
{
    EbcMainMgr *ascii = g_EbcMainMgr;
    if (ascii != 0) {
        ascii->~EbcMainMgr();
        ::operator delete(ascii);
    }
}
}
