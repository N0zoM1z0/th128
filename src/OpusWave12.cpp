#include "OpusWave12.hpp"

namespace th128 {

int __fastcall Ow12ScreenEffectDeleted(void *arg) {
    delete (LwbSimpleChainOwner *)arg;
    return 0;
}

} // namespace th128
