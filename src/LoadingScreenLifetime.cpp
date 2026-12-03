#include "ThreadInf.hpp"

namespace th128 {

extern ThreadInf g_FrameLoader;

void DestroyLoadingScreenThreadInPlace()
{
    g_FrameLoader.~ThreadInf();
}

} // namespace th128
