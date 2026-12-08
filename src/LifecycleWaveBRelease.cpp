#include "LifecycleWaveBRelease.hpp"

#include <new>

namespace th128 {
LwbIceObj *DeleteIceObj(LwbIceObj *ice)
{
    ice->Shutdown();
    ::operator delete(ice);
    return ice;
}

void DestroyIceObj()
{
    LwbIceObj *ice = g_LwbIceObj;
    if (ice != 0) {
        ice->Shutdown();
        ::operator delete(ice);
    }
}

LwbPauseOrReplay *DeletePauseOrReplay(LwbPauseOrReplay *menu)
{
    menu->~LwbPauseOrReplay();
    ::operator delete(menu);
    return menu;
}

void DestroyPauseOrReplay()
{
    LwbPauseOrReplay *menu = g_LwbPauseOrReplay;
    if (menu != 0) {
        menu->~LwbPauseOrReplay();
        ::operator delete(menu);
    }
}

LwbSimpleChainOwner *DeleteSimpleChainOwner(LwbSimpleChainOwner *owner)
{
    owner->~LwbSimpleChainOwner();
    ::operator delete(owner);
    return owner;
}

LwbHelpInf *DeleteHelpInf(LwbHelpInf *help)
{
    help->Shutdown();
    ::operator delete(help);
    return help;
}
}
