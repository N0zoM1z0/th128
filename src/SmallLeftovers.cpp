// Small functions that no code in the game calls. Each is an out-of-line copy
// the original kept; every one is written here in plain form.
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "Chain.hpp"
#include "GuiLaserWave.hpp"
#include "LaserDraw.hpp"
#include "PlayerUpdate.hpp"
#include "PostPresentUpdates.hpp"
#include "LzssStreamHelpers.hpp"

#include <math.h>
#include <stddef.h>
#include <windows.h>

extern LARGE_INTEGER g_ClockFrequency;          // 0x004D3988
extern LARGE_INTEGER g_ClockStart;              // 0x004D3990
extern double g_ClockMark;                      // 0x004D59C8
extern void *g_PostPresentTiming;               // 0x004B894C
extern void *g_PostPresentReplay;               // 0x004B8934

namespace th128 {
extern void *g_LeftoverEnemyManager;            // 0x004B8948

namespace {
struct LeftoverShotOwner
{
    unsigned char unknown000[0x10];
    AnmResource *resource;                      // +0x10
    AnmVm vm;                                   // +0x14
};

struct LeftoverPolarStep
{
    unsigned char unknown000[0x50];
    float originX, originY;                     // +0x50
    unsigned char unknown058[0x68 - 0x58];
    float angle, distance;                      // +0x68
};
}

// 0x0040B4B0: mirror a bullet off the top wall (sibling of ReflectBottomWall).
int __fastcall ReflectBulletTopWall(void *object)
{
    unsigned char *const bullet = reinterpret_cast<unsigned char *>(object);
    float &velocityY = *reinterpret_cast<float *>(bullet + 0x9DC);
    float &heading = *reinterpret_cast<float *>(bullet + 0x9F4);
    if (velocityY < 0.0f) {
        if ((bullet[0xEB8] & 0x10) == 0) {
            heading = -heading;
            velocityY = -velocityY;
        }
        return 1;
    }
    return 0;
}

// 0x0040D020
float __stdcall VectorLength2(const float *value)
{
    const float squared = value[0] * value[0] + value[1] * value[1];
    const float length = sqrtf(squared);
    return length;
}

// 0x0043E210
float *__stdcall StoreVectorAngle2(float *out, const float *value)
{
    const float angle = atan2f(value[1], value[0]);
    *out = angle;
    return out;
}

// 0x0040E710: place a point at a polar offset from its owner.
void __stdcall PlacePolarStep(const void *object, ZunVec3 *point)
{
    const LeftoverPolarStep *const step = reinterpret_cast<const LeftoverPolarStep *>(object);
    reinterpret_cast<FreezeSweepPoint *>(point)->SetPolar(step->angle, step->distance);
    point->z = 0.0f;
    point->x = step->originX + point->x;
    point->y = step->originY + point->y;
}

// 0x0040DBD0
void RunPostPresentReplayIfActive()
{
    if (g_PostPresentReplay != 0)
        UpdatePostPresentReplay();
}

// 0x004547B0
void RunPostPresentUpdates()
{
    if (g_PostPresentTiming != 0)
        UpdatePostPresentTiming();
    if (g_PostPresentReplay != 0)
        UpdatePostPresentReplay();
}

// 0x00414CA0
void __stdcall SetEnemyManagerSlot(int index, int value)
{
    reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_LeftoverEnemyManager) +
        0x80)[index] = value;
}

// 0x00427840: build a default configuration in place.
GlwConfig *__stdcall MakeDefaultConfig(GlwConfig *config)
{
    config->ResetDefaults();
    return config;
}

// 0x0043B640: rebind the player's first auxiliary VM and clear its state.
void __stdcall ResetPlayerAuxiliaryVm(void *object)
{
    LeftoverShotOwner *const owner = reinterpret_cast<LeftoverShotOwner *>(object);
    unsigned char *const bytes = reinterpret_cast<unsigned char *>(object);
    owner->resource->BindVmScript(&owner->vm, 0);
    *reinterpret_cast<unsigned int *>(bytes + 0x438EC) &= ~2u;
    *reinterpret_cast<int *>(bytes + 0xF64) = 0;
    *reinterpret_cast<int *>(bytes + 0xF68) = 0;
}

// 0x00455270: seconds since the last mark; a clock that ran backwards moves it.
double ReadSecondsSinceMark()
{
    double seconds;
    if (g_ClockFrequency.QuadPart != 0) {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        now.QuadPart -= g_ClockStart.QuadPart;
        seconds = (double)now.QuadPart / (double)g_ClockFrequency.QuadPart;
    } else {
        seconds = timeGetTime() / 1000.0;
    }
    if (g_ClockMark > seconds)
        g_ClockMark = seconds;
    return seconds - g_ClockMark;
}

// 0x004653A0: load an animation file and finish every entry before returning.
void __stdcall LoadAnmAndFinish(AnmManager *manager, int slot, const char *filename)
{
    ChainDebugLog("::loadAnim : %s\n", filename);
    AnmResource *const resource = manager->LoadAnm(slot, filename);
    if (resource != 0) {
        resource->finalizeCursor = 1;
        for (AnmResource *entry = resource; entry->finalizeCursor != 0;)
            entry = entry->FinalizeNextEntry();
    }
}

// 0x0046C280: empty the debug log.
char *ResetDebugLog()
{
    g_LsLogBuf[0] = g_LsLogBuf[0x2004] = '\0';
    return g_LsLogPtr = g_LsLogBuf;
}
}
