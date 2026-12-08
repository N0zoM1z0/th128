#pragma once
#include "StageInterp.hpp"
#include "CoreMath.hpp"

// Out-of-line copies of StageInterp<T>::SetMode that survive in several
// target TUs with no caller. Written as free functions over the interpolator:
// VC10 LTCG gives a member setter's `this` EAX, whereas these copies take the
// interpolator in ECX and the mode in EAX. The original spelling is unresolved.
namespace th128 {
typedef StageInterp<float> FloatInterp;          // mode at +0x28
typedef StageInterp<ZunVec2> Vec2Interp;         // mode at +0x38
typedef StageInterp<StageVec3> Vec3Interp;       // mode at +0x48
typedef StageInterp<StageFog> FogInterp;         // mode at +0x88

void SetStageVec3InterpMode(Vec3Interp *interp, int mode);   // 0x00407000
void SetStageFogInterpMode(FogInterp *interp, int mode);     // 0x00406BD0
void SetCardFloatInterpMode(FloatInterp *interp, int mode);  // 0x0040CE40
void SetEnemyVec2InterpMode(Vec2Interp *interp, int mode);   // 0x0041ED60
void SetAnmFloatInterpModeA(FloatInterp *interp, int mode);  // 0x0045DA70
void SetAnmVec2InterpMode(Vec2Interp *interp, int mode);     // 0x0045E120
void SetAnmVec3InterpMode(Vec3Interp *interp, int mode);     // 0x0045E420
void SetAnmFloatInterpModeB(FloatInterp *interp, int mode);  // 0x0045E650
}
