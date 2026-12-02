#include "GameThreadFactory.hpp"
#include "CleanSmallWaveA.hpp"
extern "C" th128::FrameThreadState *__stdcall GameThreadFactoryProbe(int mode, ThreadStartRoutine proc, th128::GlwConfig *settings, ThreadInf *other) {
    th128::FrameThreadState *frame = th128::CreateGameThread(mode);
    settings->ResetDefaults();
    th128::CsaStartLoaderThread(proc);
    other->Stop();
    return frame;
}
