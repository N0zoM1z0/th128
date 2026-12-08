#pragma once
#include "OpusWave06.hpp"
#include "ZeroCallMedium8.hpp"

namespace th128 {
// Further title menu child-VM helpers beside SetChildVisible/ClearChildVisible.
struct TitleMenuChildVms : Ow6TitleMenu
{
    Zc8AnmLoaded *Resource() const { return *reinterpret_cast<Zc8AnmLoaded *const *>(pad000 + 0x14); }
    void SetChildFrame(int slot, int scriptId, short frame);
    void SetChildSprite(int scriptId, int spriteId);
};
}
