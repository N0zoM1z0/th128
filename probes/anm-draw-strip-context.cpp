// The strip helpers take their manager and color from the caller's registers.
#include "../src/AnmDrawStrip.hpp"
#include "../src/AnmManager.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager;


extern "C" int __stdcall AnmDrawStripProbe(AnmManager *manager, const float *a,
    unsigned int color)
{
    return th128::AnmDrawStrip::CentredRectangle(manager, a[0], a[1], a[2], a[3], a[4], a[5], color)
        + th128::AnmDrawStrip::CornerRectangle(a[6], a[7], a[8], a[9], a[10], a[11], color + 1);
}
