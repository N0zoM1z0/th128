#pragma once

#include "AnmResource.hpp"
#include "OpusWave02.hpp"

namespace th128 {

struct PlayerOptionFixedPosition {
    int x;
    int y;
};

struct PlayerOptionFloatPosition {
    float x;
    float y;
};

// Source type hypothesis sharing the reviewed AnmResource physical layout.
struct PlayerOptionResource : AnmResource {
    AnmId CreateIndicatorVm(int scriptIndex, int initialState);
};

struct PlayerOptionPositionData {
    unsigned char unknown000[0x28];
    PlayerOptionFloatPosition unfocused[10];
    PlayerOptionFloatPosition focused[10];
};

struct PlayerOption {
    int state;
    unsigned char unknown004[0x50];
    PlayerOptionFixedPosition position;
    PlayerOptionFixedPosition previousPosition;
    PlayerOptionFixedPosition unfocusedOffset;
    PlayerOptionFixedPosition focusedOffset;
    unsigned char unknown074[0x3C];
    AnmId primaryVm;
    AnmId indicatorVm;
    unsigned char unknown0B8[0x18];
    int index;
    int needsReset;
    unsigned char unknown0D8[0x0C];
};

struct PlayerOptionGameState {
    unsigned char unknown000[8];
    int power;
    unsigned char unknown00C[0x28];
    int character;
    int shotType;
    unsigned char unknown03C[0x38];
    int rankThreshold74;
    int powerDivisor78;
};

typedef char PlayerOptionSize[(sizeof(PlayerOption) == 0xE4) ? 1 : -1];
typedef char PlayerOptionVmOffset[(offsetof(PlayerOption, primaryVm) == 0xB0) ? 1 : -1];
typedef char PlayerOptionFocusedOffset[(offsetof(PlayerOptionPositionData, focused) == 0x78) ? 1 : -1];

extern PlayerOptionGameState g_PlayerOptionGame;
extern Ow2Gauge g_PlayerOptionGauge;
extern int g_PlayerOptionPositionStarts[][16];

} // namespace th128
