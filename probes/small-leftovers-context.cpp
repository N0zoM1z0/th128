// None of these has a caller in the game; keep each argument live here.
#include "../src/AnmManager.hpp"
#include "../src/GuiLaserWave.hpp"
#include "../src/LaserDraw.hpp"

namespace th128 {
struct GlwConfig;
int __fastcall ReflectBulletTopWall(void *object);
float __stdcall VectorLength2(const float *value);
float *__stdcall StoreVectorAngle2(float *out, const float *value);
void __stdcall PlacePolarStep(const void *object, ZunVec3 *point);
void RunPostPresentReplayIfActive();
void RunPostPresentUpdates();
void __stdcall SetEnemyManagerSlot(int index, int value);
GlwConfig *__stdcall MakeDefaultConfig(GlwConfig *config);
void __stdcall ResetPlayerAuxiliaryVm(void *object);
double ReadSecondsSinceMark();
void __stdcall LoadAnmAndFinish(AnmManager *manager, int slot, const char *filename);
char *ResetDebugLog();
}

extern "C" double __stdcall SmallLeftoversProbe(void *object, float *values, ZunVec3 *point,
    int index, AnmManager *manager, const char *name, th128::GlwConfig *config)
{
    using namespace th128;
    double total = ReflectBulletTopWall(object);
    total += VectorLength2(values);
    total += *StoreVectorAngle2(values + 2, values);
    PlacePolarStep(object, point);
    RunPostPresentReplayIfActive();
    RunPostPresentUpdates();
    SetEnemyManagerSlot(index, index + 1);
    total += MakeDefaultConfig(config)->version0;
    ResetPlayerAuxiliaryVm(object);
    total += ReadSecondsSinceMark();
    LoadAnmAndFinish(manager, index, name);
    total += *ResetDebugLog();
    return total;
}
