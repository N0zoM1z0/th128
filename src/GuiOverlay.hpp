#pragma once

#include "GuiStageCleanup.hpp"

namespace th128 {

int __stdcall DrawGuiOverlay(GuiStageState *gui);
int __fastcall GuiOverlayCallback(void *gui);

} // namespace th128
