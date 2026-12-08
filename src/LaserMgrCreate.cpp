#include "LowFpuWaveB.hpp"
#include "LifecycleWaveA.hpp"
#include "CleanBatchE.hpp"

#include <new>
#include <string.h>

namespace th128 {
// Constructed form of the 0x600-byte laser manager; the list sentinel laser
// sits at +0x10 (LwaLaserMgr is the destruction view).
struct LaserMgrObject
{
    unsigned int unknown00[4];
    LfbLaserBase sentinel;              // +0x010
    unsigned char unknown5D0[0x5D8 - 0x5D0];
    int field5D8;                       // +0x5D8
    unsigned char unknown5DC[0x600 - 0x5DC];

    LaserMgrObject();
};
typedef char LaserMgrObjectSize[(sizeof(LaserMgrObject) == 0x600) ? 1 : -1];

extern LaserMgrObject *g_LaserMgrObject;  // 0x004B8A60

inline LaserMgrObject::LaserMgrObject()
{
    memset(this, 0, sizeof(*this));
    field5D8 = 0x10000;
    g_LaserMgrObject = this;
}

// 0x0042A0A0: allocate, construct and initialize the laser manager; on
// failure tear it down and return null.
LaserMgrObject *CreateLaserManager()
{
    LaserMgrObject *lasers = new LaserMgrObject();
    if (CbeInit429ea0(reinterpret_cast<CbeObj429ea0 *>(lasers)) != 0) {
        if (lasers != 0) {
            reinterpret_cast<LwaLaserMgr *>(lasers)->~LwaLaserMgr();
            ::operator delete(lasers);
        }
        return 0;
    }
    return lasers;
}
}
