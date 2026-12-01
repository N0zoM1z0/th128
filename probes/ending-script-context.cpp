#include "../src/EndingScript.hpp"
#include "../src/AnmText.hpp"
#include "../src/OpusWave10.hpp"
#include "../src/OpusWave08.hpp"
#include "../src/PauseVmCreation.hpp"
#include "../src/SoundManager.hpp"
extern "C" int __stdcall EndingScriptProbe(th128::EndingScriptState *state,
    ThreadInf *thread, ThreadStartRoutine routine, void *arg, const int *values,
    const float *position, AnmTextVmView *text, const char *format, th128::Ow10ScreenEffect *effect) {
    int result = th128::AdvanceEndingScript(state);
    result += th128::LoadEndingImage(state);
    thread->Start(routine, arg);
    th128::EnsurePauseVm(position[0], position[1]);
    th128::Ow10CreateScreenEffect(values[0], values[1], values[2], values[3], values[4], values[5]);
    effect->Start(values[0], values[1], values[2], values[3], values[4], values[5]);
    g_Chain->CreateAndRegisterCalcImmediate(th128::Ow10FadeCalc, effect, values[0]);
    g_Chain->CreateAndRegisterDrawImmediate(th128::Ow10FadeDrawB, effect, values[1]);
    g_SoundManager.PlaySfx(values[0]);
    th128::Ow8PlayBgmFile(values[0], format);
    th128::Ow8BgmPlayHeard(values[0], values[1]);
    th128::Ow8BgmFadeOut(position[0]);
    text->DrawTextAt(values[0], values[1], values[2], values[3], values[4], format, values[5]);
    return result;
}
