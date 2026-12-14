#include "NumericPopupLifecycle.hpp"

extern "C" void *__stdcall NumericPopupLifecycleProbe()
{
    return th128::CreateNumericPopupPanel();
}
