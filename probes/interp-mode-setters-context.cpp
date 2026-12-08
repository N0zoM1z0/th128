#include "../src/InterpModeSetters.hpp"
extern "C" void __stdcall InterpModeSettersProbe(th128::FloatInterp *f, th128::Vec2Interp *v2,
    th128::Vec3Interp *v3, th128::FogInterp *fog, int mode)
{
    th128::SetStageVec3InterpMode(v3, mode);
    th128::SetStageFogInterpMode(fog, mode);
    th128::SetCardFloatInterpMode(f, mode);
    th128::SetEnemyVec2InterpMode(v2, mode);
    th128::SetAnmFloatInterpModeA(f, mode + 1);
    th128::SetAnmVec2InterpMode(v2, mode + 1);
    th128::SetAnmVec3InterpMode(v3, mode + 1);
    th128::SetAnmFloatInterpModeB(f, mode + 2);
}
