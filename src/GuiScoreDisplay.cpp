#include "GuiScoreDisplay.hpp"
#include "GuiScoreRewards.hpp"
#include "PopupNotifications.hpp"

namespace th128 {

void UpdateGuiScoreDisplay() {
    int score = g_GuiRewardState.score;
    GuiScoreDisplayState *gui = g_GuiScoreDisplay;
    if (score != gui->displayedScore) {
        int step = (score - gui->displayedScore) / 32;
        if (step >= 0x8D55E)
            step = 0x8D55E;
        else if (step == 0)
            step = 1;
        if (gui->scoreStep < step)
            gui->scoreStep = step;
        if (gui->scoreStep > g_GuiRewardState.score - gui->displayedScore)
            gui->scoreStep = g_GuiRewardState.score - gui->displayedScore;
        gui->displayedScore += gui->scoreStep;
        if (gui->displayedScore >= g_GuiRewardState.score)
            gui->scoreStep = 0;
    }
    if (g_GuiRewardState.highScore < gui->displayedScore) {
        g_GuiRewardState.highScore = gui->displayedScore;
        g_GuiRewardState.field06C = g_GuiRewardState.field068;
        g_GuiRewardState.flags |= 4u;
        if ((g_GuiRewardState.flags & 4u) == 0)
            reinterpret_cast<PopupNotifications *>(gui)->Show(3, 3, 0);
    }
    if ((gui->flags & 0x10u) != 0)
        return;
    if (g_GuiRewardState.rank != 4) {
        if (gui->displayedScore < g_GuiLifeThresholds[g_GuiRewardState.extendIndex])
            return;
    } else {
        if (gui->displayedScore < g_GuiExtraLifeThresholds[g_GuiRewardState.extendIndex])
            return;
    }
    g_GuiRewardState.AddLife();
    ++g_GuiRewardState.extendIndex;
}

} // namespace th128
