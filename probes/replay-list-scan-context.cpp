// The loader is started by address through the title adapter.
#include "../src/ReplayManagerLifetime.hpp"
struct ReplayListOwner;
ReplayListOwner *g_ReplayListOwner;
namespace th128 { void DrawTitleMode11(); }
extern "C" void __stdcall ReplayListScanProbe()
{
    th128::DrawTitleMode11();
}
