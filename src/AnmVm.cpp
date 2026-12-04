#include "AnmVm.hpp"

#include <string.h>

namespace {
__forceinline void SetIdentity(float (&m)[4][4])
{
    m[0][1] = m[0][2] = m[0][3] =
    m[1][0] = m[1][2] = m[1][3] =
    m[2][0] = m[2][1] = m[2][3] =
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[0][0] = m[1][1] =
    m[2][2] = m[3][3] = 1.0f;
}

__forceinline void ResetScriptTimer(ZunTimer &timer)
{
    timer.current = 0;
    timer.currentF = 0.0f;
    timer.previous = -999999;
}

__forceinline void ResetLink(AnmVmListNode &node, AnmVm &owner)
{
    node.next = NULL;
    node.previous = NULL;
    node.vm = &owner;
}
}

// Reset a VM selected for reuse. The target clears the complete 0x4E8-byte
// object but preserves its script state and world position, then reinstates
// the default transforms and the two self-referential list sentinels.
void AnmVm::ResetForReuse()
{
    const ZunVec3 savedPosition = position;
    const int savedScriptState = scriptState;
    memset(this, 0, sizeof(AnmVm));

    scriptState = savedScriptState;
    scaleX = 1.0f;
    scaleY = 1.0f;
    scale2X = 1.0f;
    scale2Y = 1.0f;
    unknown058 = 1.0f;
    unknown05C = 1.0f;
    position = savedPosition;
    color = 0xffffffffU;

    SetIdentity(transformMatrix);

    const unsigned short flagsLow = 7;
    memcpy(&flags, &flagsLow, sizeof(flagsLow));
    ResetScriptTimer(timer070);

    viewMode = 0;
    colorTransition.duration = 0;
    effectTransition.duration = 0;
    positionTransition.duration = 0;
    scaleTransition.duration = 0;
    secondaryScaleTransition.duration = 0;
    secondaryColorTransition.duration = 0;
    secondaryEffectTransition.duration = 0;
    textureOffsetXTransition.duration = 0;
    textureOffsetYTransition.duration = 0;
    stateFlags = (stateFlags & ~0x80U) | 0x40U;

    ResetLink(managerNode, *this);
    ResetLink(childNode, *this);
}
