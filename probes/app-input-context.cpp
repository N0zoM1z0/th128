#include "Win32SysWave.hpp"

namespace th128 {
void InitializeAppInput();
}

extern "C" int WINAPI AppInputProbe(th128::WswInputSupervisor *input)
{
    th128::InitializeAppInput();
    return input->InitDirectInput();
}
