#pragma once


namespace th128 {

// ---- global input state (0x004DAFF8) ----
struct Ow4InputState {
    unsigned char pad000[0x218];
    int buttons;         // +0x218 (0x004DB210)
    int prevButtons;     // +0x21C (0x004DB214)
    int unknown220;
    int analogX;         // +0x224 (0x004DB21C)
    int analogY;         // +0x228 (0x004DB220)

    void UpdateRepeatMasks(); // 0x00411BE0
};
extern Ow4InputState g_Ow4Input;
extern void *g_Ow4GameplayState;  // 0x004B8954
void Ow4EndReplayPlayback();      // 0x00437050

// ---- 0x00441310: feed the next recorded frame into the input state ----
struct Ow4ReplayFrameHeader {
    int unknown0;
    int frameCount; // +4
};
struct Ow4ReplayStageTrack {
    unsigned short *inputs;           // +0x00
    unsigned char pad04[4];
    unsigned char *slowRates;         // +0x08
    Ow4ReplayFrameHeader *header;     // +0x0C
    int frame;                        // +0x10
    unsigned char pad14[0x24 - 0x14];
};
struct Ow4ReplayManager {
    unsigned char pad000[0x13C];
    Ow4ReplayStageTrack tracks[8];    // +0x13C
    unsigned char pad25C[0x3A0 - 0x25C];
    unsigned char slowRate;           // +0x3A0
    unsigned char pad3A1[3];
    int frameCounter;                 // +0x3A4
    unsigned char pad3A8[4];
    int stage;                        // +0x3AC

    int PlaybackFrame();
    int OnTick();
};

} // namespace th128
