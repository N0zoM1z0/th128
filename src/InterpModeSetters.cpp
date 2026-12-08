#include "InterpModeSetters.hpp"

#include <stddef.h>

namespace th128 {
typedef char FloatInterpMode[(offsetof(FloatInterp, mode) == 0x28) ? 1 : -1];
typedef char Vec2InterpMode[(offsetof(Vec2Interp, mode) == 0x38) ? 1 : -1];
typedef char Vec3InterpMode[(offsetof(Vec3Interp, mode) == 0x48) ? 1 : -1];
typedef char FogInterpMode[(offsetof(FogInterp, mode) == 0x88) ? 1 : -1];

void SetStageVec3InterpMode(Vec3Interp *interp, int mode) { interp->SetMode(mode); }
void SetStageFogInterpMode(FogInterp *interp, int mode) { interp->SetMode(mode); }
void SetCardFloatInterpMode(FloatInterp *interp, int mode) { interp->SetMode(mode); }
void SetEnemyVec2InterpMode(Vec2Interp *interp, int mode) { interp->SetMode(mode); }
void SetAnmFloatInterpModeA(FloatInterp *interp, int mode) { interp->SetMode(mode); }
void SetAnmVec2InterpMode(Vec2Interp *interp, int mode) { interp->SetMode(mode); }
void SetAnmVec3InterpMode(Vec3Interp *interp, int mode) { interp->SetMode(mode); }
void SetAnmFloatInterpModeB(FloatInterp *interp, int mode) { interp->SetMode(mode); }
}
