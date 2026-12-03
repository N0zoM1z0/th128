#include "Chain.hpp"
#include "ZeroCallMedium2.hpp"

namespace th128 {
int __fastcall InitializeRegisteredSupervisor(void *arg);
}

extern "C" ChainCallback __stdcall SupervisorRegisterInitProbe(th128::Zc2StageCamOwner *cameras)
{
    cameras->InitGameCameras();
    return th128::InitializeRegisteredSupervisor;
}
