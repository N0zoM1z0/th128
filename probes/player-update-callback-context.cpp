#include "../src/PlayerUpdate.hpp"
typedef int (__fastcall *PlayerUpdateCallbackFunction)(void *);
extern "C" PlayerUpdateCallbackFunction __stdcall PlayerUpdateCallbackProbe()
{
    return &th128::PlayerUpdateCallback;
}
