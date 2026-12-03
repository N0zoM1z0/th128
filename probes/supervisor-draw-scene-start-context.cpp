#include "Chain.hpp"

namespace th128 {
int __fastcall DrawSceneFrameStart(void *arg);
}

extern "C" ChainCallback __stdcall SupervisorDrawSceneStartProbe()
{
    return th128::DrawSceneFrameStart;
}
