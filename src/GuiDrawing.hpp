#pragma once

#include "GuiStageCleanup.hpp"

namespace th128 {

int __stdcall DrawGui(GuiStageState *gui);
int __fastcall GuiDrawCallback(void *gui);

} // namespace th128
