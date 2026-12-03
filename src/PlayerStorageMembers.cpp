#include "PlayerStorage.hpp"
#include <stdlib.h>

namespace th128 {
PlayerSubItemA::PlayerSubItemA() {}
PlayerSubItemB::PlayerSubItemB() {}

PlayerStorageVm::~PlayerStorageVm()
{
    if (extraData != 0) {
        free(extraData);
    }
    extraData = 0;
}
}
