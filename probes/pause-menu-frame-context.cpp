#include "EffectBitmapHelpers.hpp"
#include "OpusWave19.hpp"
#include "PauseMenuFrame.hpp"

extern "C" int __stdcall PauseMenuFrameContextProbe(th128::PauseMenuFrame *menu,
    EffMode558 *effect, int action)
{
    const int result = reinterpret_cast<th128::Ow19TimedPair *>(menu)->Register();
    effect->SetMode558(action);
    return result;
}
