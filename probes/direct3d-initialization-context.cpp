#include "GameErrorContext.hpp"

int __cdecl InitializeDirect3D();

extern "C" int __stdcall Direct3DInitializationProbe(GameErrorContext *errors, const char *msg)
{
    errors->Fatal("%s", msg);
    return InitializeDirect3D();
}
