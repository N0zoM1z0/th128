#include "../src/GameThreadFrame.hpp"

extern "C" th128::FrameThreadState *__stdcall GameThreadConstructionProbe(
    th128::GlwConfig *settings) {
    th128::FrameThreadState *frame = new th128::FrameThreadState;
    settings->ResetDefaults();
    return frame;
}
