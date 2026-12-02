#include "OpusWave17.hpp"
#include <stdlib.h>
#include <string.h>

namespace th128 {

namespace {
inline float Ow17RandSigned() {
    return (float)((float)g_Ow17Rng.GetU32() * (2.0 / 4294967296.0) - 1.0);
}

inline void Ow17SetTimer(ZunTimer &timer, int value) {
    timer.Initialize();
    timer.currentF = (float)value;
    timer.current = value;
    timer.previous = value - 1;
}
}

int __fastcall Ow17StartRingEffectRed(Ow17AnmVm *vm, const ZunVec3 *position) {
    Ow17RingEffectData *data = (Ow17RingEffectData *)malloc(sizeof(Ow17RingEffectData));
    vm->extraData = data;
    memset(data, 0, sizeof(Ow17RingEffectData));
    data->x = position->x;
    data->y = position->y;
    data->angle = (float)(Ow17RandSigned() * (double)3.1415927f);
    Ow17SetTimer(data->timer, 1);
    int fade = 0;
    for (int i = 0; i < 16; i++) {
        data->colors[i].argb = 0xFF0040FF;
        if (i < 8) {
            data->colors[i].bytes[2] = (unsigned char)(0xFF - (i << 5));
        } else {
            data->colors[i].bytes[3] = (unsigned char)(0xFF - (fade << 4));
            fade++;
        }
    }
    vm->position = *position;
    vm->scriptState = 13;
    return 0;
}

int __fastcall Ow17StartRingEffectGreen(Ow17AnmVm *vm, const ZunVec3 *position) {
    Ow17RingEffectData *data = (Ow17RingEffectData *)malloc(sizeof(Ow17RingEffectData));
    vm->extraData = data;
    memset(data, 0, sizeof(Ow17RingEffectData));
    data->x = position->x;
    data->y = position->y;
    data->angle = (float)(Ow17RandSigned() * (double)3.1415927f);
    Ow17SetTimer(data->timer, 1);
    int fade = 0;
    for (int i = 0; i < 16; i++) {
        data->colors[i].argb = 0xFF40FF00;
        if (i < 8) {
            data->colors[i].bytes[0] = (unsigned char)(0xFF - (i << 5));
        } else {
            data->colors[i].bytes[3] = (unsigned char)(0xFF - (fade << 4));
            fade++;
        }
    }
    vm->position = *position;
    vm->scriptState = 13;
    return 0;
}

} // namespace th128
