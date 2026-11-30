#ifndef TH128_REPLAY_WAVE1_HPP
#define TH128_REPLAY_WAVE1_HPP

#include <windows.h>

namespace th128 {

struct Rw1Vec3 {
    float x;
    float y;
    float z;
};

struct Rw1ReplayChunk {
    unsigned char pad00[4];

    void PushFps(unsigned char fps);
    int PushInput(unsigned int buttons, unsigned short extra1, unsigned short extra2);
};

struct Rw1ChunkNode {
    Rw1ReplayChunk *chunk;
};

struct Rw1StageHeader {
    unsigned int pad00;
    int frameCount;
};

struct Rw1StageState {
    unsigned char *inputStart;
    unsigned char *inputCursor;
    unsigned char *fpsStart;
    unsigned char *fpsCursor;
    Rw1StageHeader *header;
    int frameIndex;
    unsigned char pad18[0x0c];

    Rw1StageState();
    ~Rw1StageState();
};

struct Rw1InputState {
    unsigned short rawInput;
    unsigned char pad02[0x216];
    unsigned int currentButtons;
    unsigned int prevButtons;
    unsigned int pad220;
    unsigned int extra1;
    unsigned int extra2;

    void UpdateRepeatMasks();
};

struct Rw1PauseMenu {
    unsigned char pad00[0x6c];
    int vmId;
};

struct Rw1GameThread {
    unsigned char pad00[0x5a1c];
    Rw1PauseMenu *pauseMenu;
};

struct Rw1FpsCounter {
    unsigned char pad00[0x34];
    float fps;
};

struct Rw1AnmId {
    int value;
    Rw1AnmId() : value(0) {}
    Rw1AnmId(int v) : value(v) {}
};

struct Rw1AsciiInf {
    unsigned char pad00[0x1c84c];
    unsigned int color;

    Rw1AnmId __cdecl CreateTextF(const Rw1Vec3 *pos, const char *fmt, ...);
};

struct Rw1AnmManager {
    void *GetVmById(int vmId);
};

struct Rw1ChainManager {
    void Cut(void *elem);
};

struct Rw1ReplayManager {
    unsigned char pad00[0x08];
    void *calcChain1;
    void *drawChain;
    int mode;
    unsigned char pad14[0x04];
    void *headerBuf;
    void *fileBuf;
    void *stageBufs[17];
    unsigned char pad64[0xcc];
    Rw1ChunkNode *currentChunkNode;
    unsigned char pad134[0x04];
    Rw1StageState stages[17];
    unsigned char pad39c[0x04];
    unsigned char currentFps;
    unsigned char pad3a1[0x03];
    int frameCounter;
    void *calcChain2;
    int currentStageIndex;
    unsigned char pad3b0[0x104];

    ~Rw1ReplayManager();
    void FreeStageChunks(int stageIndex);
    Rw1ChunkNode *AdvanceChunk(int stageIndex);
    int OnCalcRecord();
    int OnCalcPlayback();
    int OnDraw();
};

void HandleReplayEnd();

extern Rw1ReplayManager *g_Rw1ReplayManager;
extern Rw1ChainManager *g_Rw1ChainManager;
extern unsigned int g_Rw1SupervisorFlags;
extern CRITICAL_SECTION g_Rw1ChainCritSec;
extern unsigned char g_Rw1ChainCritSecDepth;
extern int g_Rw1GameActive;
extern Rw1InputState g_Rw1InputState;
extern Rw1GameThread *g_Rw1GameThread;
extern Rw1FpsCounter *g_Rw1FpsCounter;
extern Rw1AnmManager *g_Rw1AnmManager;
extern Rw1AsciiInf *g_Rw1AsciiInf;

} // namespace th128

#endif
