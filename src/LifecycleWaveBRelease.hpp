#pragma once
#include "LifecycleWaveB.hpp"

namespace th128 {
// Out-of-line deletions of LifecycleWaveB owners; none of the self deletions
// has a remaining caller.
LwbIceObj *DeleteIceObj(LwbIceObj *ice);                          // 0x0040EA60
void DestroyIceObj();                                             // 0x0040EA80
LwbPauseOrReplay *DeletePauseOrReplay(LwbPauseOrReplay *menu);    // 0x00436700
void DestroyPauseOrReplay();                                      // 0x00436720
LwbSimpleChainOwner *DeleteSimpleChainOwner(LwbSimpleChainOwner *owner); // 0x00457290
LwbHelpInf *DeleteHelpInf(LwbHelpInf *help);                      // 0x00427C90
}
