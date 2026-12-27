#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmViewport.hpp"
#include <math.h>

extern float g_AnmProjectedFogStart; // 0x004D3168
extern ZunVec3 g_AnmProjectedFogColor; // 0x004D3170, B/G/R as floats

namespace AnmDrawLeaf {
int __fastcall BuildProjectedSprite(AnmVm *vm);

namespace {
struct FogCamera {
    ZunVec3 position;
    unsigned char unknown00C[0xFC - 0x0C];
    float fogStart, fogEnd;
};
static_assert(offsetof(FogCamera, fogStart) == 0xFC, "fog range operands");

union FogColor {
    unsigned int value;
    struct {
        unsigned char blue, green, red, alpha;
    } channel;
};

inline unsigned char Modulate(unsigned char component, unsigned char factor) {
    unsigned int scaled = (static_cast<unsigned int>(component) * factor) >> 7;
    if (scaled >= 256)
        scaled = 255;
    return static_cast<unsigned char>(scaled);
}

inline AnmDrawVector Add(const ZunVec3 &a, const ZunVec3 &b) {
    AnmDrawVector result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return result;
}

inline AnmDrawVector Subtract(const ZunVec3 &a, const ZunVec3 &b) {
    AnmDrawVector result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;
    return result;
}

inline unsigned char MixChannel(unsigned char value, int fog, float fade) {
    return static_cast<unsigned char>(value - static_cast<int>((value - fog) * fade));
}

inline unsigned char FadeAlpha(unsigned char value, float fade) {
    return static_cast<unsigned char>(static_cast<int>(value * (1.0f - fade)));
}
}

int __stdcall ProjectedFogSprite(AnmManager *manager, AnmVm *vm) {
    if (BuildProjectedSprite(vm) != 0)
        return -1;

    const FogCamera &camera = *reinterpret_cast<const FogCamera *>(g_AnmSpriteViewport);
    const float range = camera.fogStart - camera.fogEnd;
    const AnmDrawVector world = Add(Add(vm->position, vm->secondaryPosition), vm->alternatePosition);
    const AnmDrawVector delta = Subtract(world, camera.position);
    const float lengthSquared = delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
    const float distance = sqrtf(lengthSquared);
    float fade;
    FogColor color, secondary;
    switch ((vm->flags >> 16) & 3u) {
    case 0:
    case 1: {
        color.value = ((vm->flags >> 16) & 3u) == 0 ? vm->color : vm->secondaryColor;
        if (manager->colorModulationEnabled) {
            color.channel.red = Modulate(color.channel.red, manager->colorModulation[2]);
            color.channel.green = Modulate(color.channel.green, manager->colorModulation[1]);
            color.channel.blue = Modulate(color.channel.blue, manager->colorModulation[0]);
            color.channel.alpha = Modulate(color.channel.alpha, manager->colorModulation[3]);
        }
        if (g_AnmProjectedFogStart < distance) {
            fade = (g_AnmProjectedFogStart - distance) / range;
            if (fade >= 1.0f)
                return -1;
            unsigned char *out = reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[0].color);
            const int blue = static_cast<int>(g_AnmProjectedFogColor.x);
            out[0] = MixChannel(color.channel.blue, blue, fade);
            const int green = static_cast<int>(g_AnmProjectedFogColor.y);
            out[1] = MixChannel(color.channel.green, green, fade);
            const int red = static_cast<int>(g_AnmProjectedFogColor.z);
            out[2] = MixChannel(color.channel.red, red, fade);
            out[3] = FadeAlpha(color.channel.alpha, fade);
            color.value = g_AnmSpriteVertices[0].color;
        } else {
            g_AnmSpriteVertices[0].color = color.value;
        }
        g_AnmSpriteVertices[1].color = color.value;
        g_AnmSpriteVertices[2].color = color.value;
        g_AnmSpriteVertices[3].color = color.value;
        break;
    }
    case 2:
    case 3: {
        color.value = vm->color;
        secondary.value = vm->secondaryColor;
        if (manager->colorModulationEnabled) {
            color.channel.red = Modulate(color.channel.red, manager->colorModulation[2]);
            color.channel.green = Modulate(color.channel.green, manager->colorModulation[1]);
            color.channel.blue = Modulate(color.channel.blue, manager->colorModulation[0]);
            color.channel.alpha = Modulate(color.channel.alpha, manager->colorModulation[3]);
            secondary.channel.red = Modulate(secondary.channel.red, manager->colorModulation[2]);
            secondary.channel.green = Modulate(secondary.channel.green, manager->colorModulation[1]);
            secondary.channel.blue = Modulate(secondary.channel.blue, manager->colorModulation[0]);
            secondary.channel.alpha = Modulate(secondary.channel.alpha, manager->colorModulation[3]);
        }
        if (g_AnmProjectedFogStart < distance) {
            fade = (g_AnmProjectedFogStart - distance) / range;
            if (fade >= 1.0f)
                return -1;
            unsigned char *first = reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[0].color);
            unsigned char *last = reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[3].color);
            const int blue = static_cast<int>(g_AnmProjectedFogColor.x);
            first[0] = MixChannel(color.channel.blue, blue, fade);
            const int green = static_cast<int>(g_AnmProjectedFogColor.y);
            first[1] = MixChannel(color.channel.green, green, fade);
            const int red = static_cast<int>(g_AnmProjectedFogColor.z);
            first[2] = MixChannel(color.channel.red, red, fade);
            first[3] = FadeAlpha(color.channel.alpha, fade);
            last[0] = MixChannel(secondary.channel.blue, blue, fade);
            last[1] = MixChannel(secondary.channel.green, green, fade);
            last[2] = MixChannel(secondary.channel.red, red, fade);
            last[3] = FadeAlpha(secondary.channel.alpha, fade);
        } else {
            g_AnmSpriteVertices[0].color = color.value;
            g_AnmSpriteVertices[3].color = secondary.value;
        }
        if (((vm->flags >> 16) & 3u) == 2) {
            g_AnmSpriteVertices[1].color = g_AnmSpriteVertices[3].color;
            g_AnmSpriteVertices[2].color = g_AnmSpriteVertices[0].color;
        } else {
            g_AnmSpriteVertices[2].color = g_AnmSpriteVertices[3].color;
            g_AnmSpriteVertices[1].color = g_AnmSpriteVertices[0].color;
        }
        break;
    }
    }
    return SubmitSprite(manager, vm, 2);
}
}
