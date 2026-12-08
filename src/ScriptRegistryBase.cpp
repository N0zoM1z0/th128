#include "ScriptRegistryBase.hpp"

#include <string.h>

typedef char SptRegistryBaseSize[(sizeof(SptRegistryBase) == 0x1098) ? 1 : -1];

SptRegistryBase::SptRegistryBase()
    : vtbl(&g_SptRegistryBaseVtbl)
    , field1090(0)
    , field1094(0)
{
    memset(this, 0, sizeof(SptRegistryBase));
}
