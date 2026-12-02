#include "FreezeTrackedArea.hpp"
extern "C" th128::FreezeTrackedArea *__stdcall FreezeTrackedAreaProbe(th128::FreezeTrackedAreaManager *manager,
    th128::FreezeTrackedArea *area, const ZunVec3 *point, float radius, int frames, int kind,
    AnmManager *anm, AnmId id)
{
    if (anm->GetVmById(id) != 0) area->Clear();
    return manager->Create(point, radius, frames, kind);
}
