#pragma once

namespace th128 {

// Partial GUI view; signed step is observed by the score catch-up comparisons.
struct GuiScoreDisplayState {
    unsigned char unknown000[0x58FC];
    int displayedScore;
    int scoreStep;
    unsigned char unknown5904[0x100];
    unsigned int flags;
};

extern GuiScoreDisplayState *g_GuiScoreDisplay;
extern int g_GuiLifeThresholds[];
extern int g_GuiExtraLifeThresholds[];
void UpdateGuiScoreDisplay();

} // namespace th128
