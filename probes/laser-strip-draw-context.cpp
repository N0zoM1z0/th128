// The draw slot is reached through the strip laser vtable.
#include "../src/AnmManager.hpp"
#include "../src/LaserStripDraw.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager;

extern "C" int __stdcall LaserStripDrawProbe(int)
{
    th128::LaserStripDraw *laser = new th128::LaserStripDraw;
    return laser->Draw();
}
