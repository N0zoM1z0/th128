#include "../src/GuiScoreDisplay.hpp"
#include "../src/GuiScoreRewards.hpp"
#include "../src/PopupNotifications.hpp"
#include "../src/AnmResource.hpp"
#include "../src/SoundManager.hpp"

SoundManager g_SoundManager;
SfxDesc g_SfxTable[80];
SoundManager *g_GuiScoreProbeSoundManager = &g_SoundManager;

extern "C" unsigned int __stdcall GuiScoreDisplayProbe(
    th128::GuiRewardState *state, PopupNotifications *popup, int kind, int value, int sound,
    AnmResource *resource, const ZunVec3 *position, int script,
    int initialState, unsigned int flags) {
    th128::UpdateGuiScoreDisplay();
    state->AddLife();
    state->AddLifePieces(value);
    popup->Show(kind, kind, value);
    g_SoundManager.PlaySfx(sound);
    AnmId created = resource->CreateVmByScript(script, position, initialState, flags);
    return created.id;
}
