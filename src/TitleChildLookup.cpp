#include "OpusWave14.hpp"
#include "AnmHelpers.hpp"

namespace th128 {

unsigned int *__stdcall FindTitleChildId(int slot, Ow14TitleMenu *menu, unsigned int *result, int script)
{
    AnmHelpers::FindChildIdByIdPtr(result, &menu->ids[slot], script);
    return result;
}

} // namespace th128
