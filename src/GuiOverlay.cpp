#include "GuiOverlay.hpp"
#include "AsciiNumber.hpp"
#include "CardInf.hpp"
#include "EnemyDropHelpers.hpp"
#include "MiscWaveC1.hpp"
#include "ReplayInitBatch.hpp"
#include "AnmHelpers.hpp"

#include <string.h>

namespace th128 {

struct OverlayPosition : ZunVec3 {
    OverlayPosition(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

static inline AnmVm *ResolveOverlayVm(AnmId *id) {
    const AnmId current = *id;
    AnmVm *vm = g_AnmManager->GetVmById(current);
    if (vm == NULL)
        id->id = 0;
    return vm;
}

static inline void SetOverlayScale(float x, float y) {
    g_AsciiInf->scaleX = x;
    g_AsciiInf->scaleY = y;
}

static inline int HighScoreContinues(const RibGameState &state) {
    // The saved high-score digit is separate from the current digit at +0x68.
    int count;
    memcpy(&count, state.pad6c, sizeof(count));
    return count;
}

static inline int PrepareOverlayHighScore(int &horizontal, unsigned char &alpha, int &vertical,
    unsigned int &packed, const AnmVm &vm, const RibGameState &game) {
    horizontal = 4;
    alpha = (unsigned char)(vm.color >> 24);
    vertical = 1;
    const int display = game.pad00 * 10 + HighScoreContinues(game);
    packed = 0xFFC0FFC0u;
    return display;
}

int __stdcall DrawGuiOverlay(GuiStageState *gui) {
    if (ResolveOverlayVm(&gui->id58CC) != NULL) {
        OverlayPosition position(320.0f, 200.0f, 0.0f);
        unsigned char alpha = (unsigned char)(ResolveOverlayVm(&gui->id58CC)->color >> 24);
        g_AsciiInf->unknown1C878 = 0;
        g_AsciiInf->unknown1C87C = 0;
        g_AsciiInf->color.channels.alpha = alpha;
        g_AsciiInf->alignmentY = 1;
        g_AsciiInf->alignmentX = 4;
        static_cast<AsciiNumberText *>(g_AsciiInf)->CreateCommaNumber(gui->unknown5A38, &position);
        g_AsciiInf->alignmentX = 0;
        g_AsciiInf->alignmentY = 0;
        g_AsciiInf->color.channels.alpha = 255;
        g_AsciiInf->unknown1C878 = 1;
        g_AsciiInf->unknown1C87C = 1;
    }

    if (gui->field58D8 != 0) {
        OverlayPosition position(318.0f, 240.0f, 0.0f);
        AnmVm *vm = ResolveOverlayVm(&gui->id58D4);
        if (g_CardInf == NULL) {
            gui->field58D8 = 0;
            AnmHelpers::DeleteVmByIdPtr(&gui->id58D4);
        } else if (vm == NULL) {
            gui->field58D8 = 0;
        } else {
            g_AsciiInf->color.channels.alpha = (unsigned char)(vm->color >> 24);
            g_AsciiInf->alignmentY = 1;
            g_AsciiInf->alignmentX = 4;
            int seconds = g_CardInf->completedFrameCount / 60;
            if (seconds >= 1000)
                seconds = 999;
            g_AsciiInf->CreateTextF(&position, "%3d.", seconds);
            SetOverlayScale(0.6f, 0.6f);
            position.x = 368.0f;
            position.y = 246.0f;
            int frames = g_CardInf->completedFrameCount;
            g_AsciiInf->CreateTextF(&position, "%.2ds", (frames % 60) * 100 / 60);
            position.x = 318.0f;
            position.y = 256.0f;
            g_AsciiInf->color.value = 0xFF808080u;
            SetOverlayScale(1.0f, 1.0f);
            g_AsciiInf->color.channels.alpha = (unsigned char)(vm->color >> 24);
            int bestSeconds, bestFraction;
            Mc1DecodeEncodedPair(&bestSeconds, &bestFraction);
            g_AsciiInf->CreateTextF(&position, "%3d.", bestSeconds);
            SetOverlayScale(0.6f, 0.6f);
            position.x = 368.0f;
            position.y = 262.0f;
            g_AsciiInf->CreateTextF(&position, "%.2ds", bestFraction);
            SetOverlayScale(1.0f, 1.0f);
            g_AsciiInf->color.channels.alpha = 255;
            g_AsciiInf->alignmentX = 0;
            g_AsciiInf->alignmentY = 0;
            g_AsciiInf->color.value = 0xFFFFFFFFu;
        }
    }

    OverlayPosition position(128.0f, 16.0f, 0.0f);
    const int display = PrepareOverlayHighScore(g_AsciiInf->alignmentX, g_AsciiInf->color.channels.alpha,
        g_AsciiInf->alignmentY, g_AsciiInf->color.value, gui->worldVms[0].vm,
        g_RibGameState);
    static_cast<AsciiNumberText *>(g_AsciiInf)->CreateCommaNumber(display, &position);

    const OverlayPosition scorePosition(512.0f, 16.0f, 0.0f);
    g_AsciiInf->unknown1C878 = 2;
    g_AsciiInf->unknown1C87C = 1;
    g_AsciiInf->color.value = 0xFFFFFFC0u;
    const int points = gui->scoreSnapshot;
    memcpy(&position.x, &scorePosition.x, sizeof(position.x));
    memcpy(&position.y, &scorePosition.y, sizeof(position.y));
    const int tens = points * 10;
    const int continues = g_RibGameState.field68;
    memcpy(&position.z, &scorePosition.z, sizeof(position.z));
    static_cast<AsciiNumberText *>(g_AsciiInf)->CreateCommaNumber(tens + continues, &position);

    SetOverlayScale(1.0f, 1.0f);
    g_AsciiInf->color.value = 0xFFFFFFFFu;
    g_AsciiInf->alignmentY = 2;
    g_AsciiInf->unknown1C878 = 0;
    g_AsciiInf->unknown1C87C = 1;
    const OverlayPosition chanceAnchor(576.0f, 70.0f, 0.0f);
    const int chance = g_RibGameState.fieldA4;
    memcpy(&position.y, &chanceAnchor.y, sizeof(position.y));
    memcpy(&position.x, &chanceAnchor.x, sizeof(position.x));
    memcpy(&position.z, &chanceAnchor.z, sizeof(position.z));
    if (chance > 0)
        g_AsciiInf->CreateTextF(&position, "%d%%", chance / 100);
    else
        g_AsciiInf->CreateTextF(&position, "0%%");

    position = OverlayPosition(576.0f, 118.0f, 0.0f);
    g_AsciiInf->CreateTextF(&position, "%d%%", g_RibGameState.padAC / 100);
    position = OverlayPosition(576.0f, 166.0f, 0.0f);
    g_AsciiInf->CreateTextF(&position, "%d%%", g_RibGameState.fieldB0 / 100);
    position = OverlayPosition(576.0f, 358.0f, 0.0f);
    g_AsciiInf->CreateTextF(&position, "%d%%", (int)g_RibGameState.floatA0);
    g_AsciiInf->color.value = 0xFFFFFFFFu;
    g_AsciiInf->unknown1C878 = 1;
    g_AsciiInf->unknown1C87C = 1;
    g_AsciiInf->color.channels.alpha = 255;
    g_AsciiInf->alignmentX = 0;
    g_AsciiInf->alignmentY = 0;

    if (g_DropEnemyMgr != NULL && gui->field5A24 >= 0 &&
        (g_DropEnemyMgr->arr5C[0] != 0 || g_DropEnemyMgr->arr5C[1] != 0) &&
        (g_DropEnemyMgr->flags7C & 1u) == 0 && gui->dialog == NULL) {
        OverlayPosition timerPosition(344.0f, 16.0f, 0.0f);
        g_AsciiInf->alignmentY = 1;
        g_AsciiInf->unknown1C87C = 1;
        g_AsciiInf->color.value = gui->inlineVmA.vm.color;
        g_AsciiInf->alignmentX = 10;
        g_AsciiInf->unknown1C878 = 2;
        SetOverlayScale(gui->inlineVmA.vm.scaleX, gui->inlineVmA.vm.scaleX);
        g_AsciiInf->CreateTextF(&timerPosition, "%2d.", gui->field5A24);
        timerPosition.y = 26.0f;
        SetOverlayScale(0.5f, 0.5f);
        g_AsciiInf->unknown1C878 = 1;
        g_AsciiInf->unknown1C87C = 1;
        g_AsciiInf->CreateTextF(&timerPosition, "%.2d", gui->unknown5A28);
        SetOverlayScale(1.0f, 1.0f);
        g_AsciiInf->alignmentY = 0;
        g_AsciiInf->alignmentX = 0;
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        g_AsciiInf->unknown1C878 = 1;
        g_AsciiInf->unknown1C87C = 1;
    }
    return 1;
}

int __fastcall GuiOverlayCallback(void *gui) {
    return DrawGuiOverlay(static_cast<GuiStageState *>(gui));
}

} // namespace th128
