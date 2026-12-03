#include "AnmManager.hpp"

namespace th128 {
void __stdcall SetVmPositionByHandle(AnmId *handle, const ZunVec3 &position);
void __stdcall SetVmPositionByHandlePeer(AnmId *handle, const ZunVec3 &position);
void __stdcall SetVmZAngleByHandle(AnmId *handle, float z);
void __stdcall SetVmGamePositionByHandle(AnmId *handle, const ZunVec3 &position);
}

extern "C" AnmVm *__stdcall PositionLookupProbe(AnmManager *manager, AnmId *firstId, AnmId *secondId,
                                                const ZunVec3 *pos, float rotation)
{
    th128::SetVmPositionByHandle(firstId, *pos);
    th128::SetVmZAngleByHandle(firstId, rotation);
    th128::SetVmPositionByHandlePeer(secondId, *pos);
    th128::SetVmGamePositionByHandle(secondId, *pos);
    return manager->GetVmById(*firstId);
}
