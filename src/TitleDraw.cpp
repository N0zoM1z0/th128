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

int TitleDrawState::Draw() {
    switch (mode) {
    case 11:
        reinterpret_cast<TitleReplayDetail *>(this)->Draw();
        break;
    case 10:
        AsDrawPlayerDataMenu(reinterpret_cast<AsScoreMenu *>(this));
        break;
    case 14:
        AsDrawHighScoreMenu(reinterpret_cast<AsScoreMenu *>(this));
        break;
    case 15:
        AsDrawReplayMenu(reinterpret_cast<AsReplayMenu *>(this));
        break;
    }
    return 1;
}
}

int __fastcall CbeCb445c90(void *arg) {
    return static_cast<th128::TitleDrawState *>(arg)->Draw();
}
