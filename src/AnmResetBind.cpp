#include "AnmResetBind.hpp"

namespace th128 {
int AnmSpriteVm::ResetAndBind(AnmResource *anm, int spriteId)
{
    ResetForReuse();
    resource = anm;
    return reinterpret_cast<AnmSpriteResourceView *>(anm)->SetSprite(
        reinterpret_cast<Zc8AnmVm *>(this), spriteId);
}
}
