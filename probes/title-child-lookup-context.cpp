#include "OpusWave14.hpp"

namespace th128 {
unsigned int *__stdcall FindTitleChildId(int slot, Ow14TitleMenu *menu, unsigned int *result, int script);
}

extern "C" unsigned int *__stdcall TitleChildProbe(th128::Ow14TitleMenu *menu, int slot,
                                                    unsigned int *result, int script)
{
    return th128::FindTitleChildId(slot, menu, result, script);
}
