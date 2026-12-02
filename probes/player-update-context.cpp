#include "../src/PlayerUpdate.hpp"
typedef int (__stdcall *PlayerUpdateFunction)(th128::PlayerUpdateState *);
extern "C" PlayerUpdateFunction __stdcall PlayerUpdateProbe()
{
    return &th128::UpdatePlayerState;
}
