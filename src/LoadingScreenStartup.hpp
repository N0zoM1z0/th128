#pragma once
#include "AnmResource.hpp"
#include "LoadingScreenCancel.hpp"

namespace th128 {
struct LoadingScreenStartupView {
    unsigned char unknown000[0x58C];
    AnmResource *resource;
    unsigned char unknown590[0x93C - 0x590];
    int state;

    void Start(const ZunVec3 &position);
    void StartPeer(const ZunVec3 &position);

};

typedef char LoadingScreenStartupState[(offsetof(LoadingScreenStartupView, state) == 0x93C) ? 1 : -1];
}
