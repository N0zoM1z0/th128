#include "DebugMenuAllocation.hpp"
#include "CleanBatchD.hpp"
typedef int (__stdcall *MenuRegistration)(CbdChainOwner *);
extern "C" int __stdcall OpusWave05Probe(th128::Ow5ScoreMenu *, th128::Ow5ScoreMenu *);
extern "C" th128::Ow5MenuOwner *__stdcall DebugMenuAllocationProbe(
    th128::Ow5ScoreMenu *menu, th128::Ow5ScoreMenu *other,
    th128::Ow5MenuOwner *owner, int *result, MenuRegistration *registration)
{
    *registration = CbdReg411040;
    *result = OpusWave05Probe(menu, other);
    th128::ReleaseDebugMenuOwner(owner);
    return th128::CreateDebugMenuOwner();
}
