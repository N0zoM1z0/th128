#include "SoundTestPanelCtor.hpp"

#include <stddef.h>
#include <string.h>

namespace th128 {
typedef char SoundTestMeterSlotSize[(sizeof(SoundTestMeterSlot) == 0x40) ? 1 : -1];
typedef char SoundTestPanelMeters[(offsetof(SoundTestPanelState, meters) == 0x500) ? 1 : -1];
typedef char SoundTestPanelSize[(sizeof(SoundTestPanelState) == 0x840) ? 1 : -1];

SoundTestMeterSlot::SoundTestMeterSlot()
{
}

SoundTestPanelState::SoundTestPanelState()
{
    memset(this, 0, sizeof(SoundTestPanelState));
    flags |= 2;
    g_SoundTestPanelState = this;
}
}
