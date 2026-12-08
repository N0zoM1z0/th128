#include "../src/VmIdRelease.hpp"
namespace th128 { FreezeVmOwner *g_FreezeVmOwner; }
extern "C" AnmVm *__stdcall AnmHelpersProbe(
    AnmVm *v1, AnmVm *v2, const ZunVec3 *p1, const ZunVec3 *p2,
    AnmId *id1, AnmId *id2, unsigned int *out1, unsigned int *out2,
    int s1, int s2, float f1, float f2, unsigned int c1, unsigned int c2,
    void *t1, void *t2);
extern "C" void __stdcall VmIdReleaseProbe(th128::VmIdOwner68 *owner, AnmId *id)
{
    AnmHelpersProbe(0, 0, 0, 0, id, id, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, 0);
    owner->DeleteVm();
    th128::EndFreezeVm();
    AnmHelpers::DeleteVmByIdPtr(id);
}
