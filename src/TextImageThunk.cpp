#include "TextImageLifetime.hpp"

namespace th128 {
// 0x004516A0: forwarding entry placed just before DestroyTextImage.
bool __stdcall DestroyTextImageForwarder()
{
    return DestroyTextImage();
}
}
