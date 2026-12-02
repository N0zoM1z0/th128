#include "GameThreadFactory.hpp"
#include "GameThreadStartup.hpp"
#include "D3d9WindowWave.hpp"
#include "CleanSmallWaveA.hpp"
#include "Supervisor.hpp"
#include <d3d9.h>
namespace th128 {
FrameThreadState *__stdcall CreateGameThread(int replayMode) {
    FrameThreadState *frame = new FrameThreadState;
    g_DwwKeyRepeat[0] = 0;
    g_Supervisor.d3dDevice->EvictManagedResources();
    frame->flags |= 4u;
    g_FrameThread = frame;
    frame->replayMode = replayMode;
    CsaStartLoaderThread(reinterpret_cast<ThreadStartRoutine>(&GameThreadStartupEntry));
    return frame;
}
}
