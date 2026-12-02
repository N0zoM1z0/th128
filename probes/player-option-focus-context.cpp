#include "../src/PlayerOptionFocus.hpp"
extern "C" void __stdcall PlayerOptionFocusProbe(th128::PlayerOptionFocusState *a,
    th128::PlayerOptionFocusState *b, AnmId id, short interrupt)
{
    a->UpdateFocus();
    b->UpdateFocus();
    g_AnmManager->StopVmById(id, interrupt);
}
