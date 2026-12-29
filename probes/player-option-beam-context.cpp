// Keep the real option-beam callback beside the other player sound callers.
#include "../src/PlayerShotUpdate.hpp"
#include "../src/PlayerUpdate.hpp"

typedef int (__stdcall *PlayerSystemFunction)(th128::PlayerUpdateState *);
extern "C" PlayerSystemFunction __stdcall PlayerUpdateCalleesProbe();
th128::ShotUpdateCallback volatile g_PlayerOptionBeamProbe;

extern "C" PlayerSystemFunction __stdcall PlayerOptionBeamProbe()
{
    g_PlayerOptionBeamProbe = th128::UpdateOptionBeamShot;
    return PlayerUpdateCalleesProbe();
}
