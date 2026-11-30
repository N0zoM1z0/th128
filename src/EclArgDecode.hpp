#pragma once
#include "EclVmHelpers.hpp"
#include <stddef.h>

namespace th128 {
struct EclArgVmView {
    void *vtable;
    EclContext *context;
    int DecodeInt(int index, int value);
    float DecodeFloat(int index, float value);
};
struct EclArgEnemyView {
    unsigned char unknown[0x3F7C];
    EclArgVmView *vm;
    int DecodeInt(int index, int value);
    float DecodeFloat(int index, float value);
};
typedef char EclArgEnemyVmOffset[(offsetof(EclArgEnemyView, vm) == 0x3F7C) ? 1 : -1];
}
