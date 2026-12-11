#include "AsciiScreenDraw.hpp"
#include "CleanBatchE.hpp"
#include "TitleReplayDetail.hpp"

namespace th128 {
struct TitleDrawState {
    unsigned char unknown000[0x1C];
    int mode;

    int Draw();
};
static_assert(offsetof(TitleDrawState, mode) == 0x1C, "title draw mode");

// Both original draw entries contain their own copies of this dispatch.
__forceinline int DrawTitlePage(TitleDrawState *title) {
    switch (title->mode) {
    case 11:
        reinterpret_cast<TitleReplayDetail *>(title)->Draw();
        break;
    case 10:
        AsDrawPlayerDataMenu(reinterpret_cast<AsScoreMenu *>(title));
        break;
    case 14:
        AsDrawHighScoreMenu(reinterpret_cast<AsScoreMenu *>(title));
        break;
    case 15:
        AsDrawReplayMenu(reinterpret_cast<AsReplayMenu *>(title));
        break;
    }
    return 1;
}

int TitleDrawState::Draw() {
    return DrawTitlePage(this);
}
}

int __fastcall CbeCb445c90(void *arg) {
    return th128::DrawTitlePage(static_cast<th128::TitleDrawState *>(arg));
}
