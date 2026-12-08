#include "EclVmArgWrappers.hpp"

namespace th128 {
int EclRunVmArgs::GetIntArg(int argIndex)
{
    return activeContext->GetIntArg(argIndex);
}
}

float EclVmArgs::GetFloatArg(int argIndex)
{
    return activeContext->GetFloatArg(argIndex);
}

float *EclVmArgs::GetFloatArgPtr(int argIndex)
{
    return activeContext->GetFloatArgPtr(argIndex);
}
