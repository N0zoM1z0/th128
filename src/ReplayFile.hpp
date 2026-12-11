#pragma once

namespace th128 {
struct ReplayManagerView;

ReplayManagerView *__stdcall LoadReplaySlot(const char *path); // 0x004410F0

struct ReplayPlayerName {
    char text[9];

    int SaveReplay(const char *path, int finishStage) const;    // 0x00441620
};
} // namespace th128
