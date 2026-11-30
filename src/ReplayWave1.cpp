#include "ReplayWave1.hpp"

namespace th128 {

static inline void CutChainLocked(void *elem) {
    if ((g_Rw1SupervisorFlags & 0x8000u) != 0) {
        EnterCriticalSection(&g_Rw1ChainCritSec);
        ++g_Rw1ChainCritSecDepth;
    }
    g_Rw1ChainManager->Cut(elem);
    if ((g_Rw1SupervisorFlags & 0x8000u) != 0) {
        LeaveCriticalSection(&g_Rw1ChainCritSec);
        --g_Rw1ChainCritSecDepth;
    }
}

Rw1ReplayManager::~Rw1ReplayManager() {
    operator delete(this->headerBuf);
    for (int i = 0; i < 17; ++i) {
        this->FreeStageChunks(i);
    }
    operator delete(this->fileBuf);
    this->fileBuf = 0;
    for (int i = 0; i < 17; ++i) {
        operator delete(this->stageBufs[i]);
        this->stageBufs[i] = 0;
    }
    if (this->calcChain1 != 0) {
        CutChainLocked(this->calcChain1);
    }
    if (this->calcChain2 != 0) {
        CutChainLocked(this->calcChain2);
    }
    if (this->drawChain != 0) {
        CutChainLocked(this->drawChain);
    }
    if (this == g_Rw1ReplayManager) {
        g_Rw1ReplayManager = 0;
    }
}

int Rw1ReplayManager::OnCalcRecord() {
    if (g_Rw1GameActive == 0) {
        return 1;
    }
    unsigned int prev = g_Rw1InputState.currentButtons;
    g_Rw1InputState.currentButtons = g_Rw1InputState.rawInput;
    g_Rw1InputState.prevButtons = prev;
    g_Rw1InputState.UpdateRepeatMasks();

    if (g_Rw1GameThread == 0) {
        return 1;
    }
    Rw1PauseMenu *pm = g_Rw1GameThread->pauseMenu;
    if (pm != 0) {
        if (g_Rw1AnmManager->GetVmById(pm->vmId) != 0) {
            return 1;
        }
        pm->vmId = 0;
    }
    if (this->frameCounter < 0) {
        return 1;
    }
    if ((this->frameCounter % 30) == 0) {
        double rounded = (double)g_Rw1FpsCounter->fps + 0.5;
        unsigned char fpsByte;
        if (rounded >= 256.0) {
            fpsByte = 255;
        } else {
            fpsByte = (unsigned char)(int)rounded;
        }
        this->currentChunkNode->chunk->PushFps(fpsByte);
    }
    if (this->currentChunkNode->chunk->PushInput(
            g_Rw1InputState.currentButtons,
            (unsigned short)g_Rw1InputState.extra1,
            (unsigned short)g_Rw1InputState.extra2) != 0) {
        this->currentChunkNode = this->AdvanceChunk(this->currentStageIndex);
    }
    ++this->frameCounter;
    return 1;
}

int Rw1ReplayManager::OnCalcPlayback() {
    if (g_Rw1GameActive == 0) {
        return 1;
    }
    int stage = this->currentStageIndex;
    if (this->stages[stage].frameIndex < 0) {
        g_Rw1InputState.currentButtons = 0;
        g_Rw1InputState.extra1 = 0;
        g_Rw1InputState.extra2 = 0;
        return 1;
    }
    if (stage >= 0) {
        g_Rw1InputState.prevButtons = g_Rw1InputState.currentButtons;
        int curFrame = this->stages[this->currentStageIndex].frameIndex;
        if (curFrame < this->stages[this->currentStageIndex].header->frameCount) {
            unsigned short *p = (unsigned short *)this->stages[this->currentStageIndex].inputCursor;
            if (p[0] == 0xffff && p[1] == 0xffff && p[2] == 0xffff) {
                g_Rw1InputState.currentButtons = 0;
                g_Rw1InputState.extra1 = 0;
                g_Rw1InputState.extra2 = 0;
                HandleReplayEnd();
                return 1;
            }
            g_Rw1InputState.currentButtons = p[0];
            g_Rw1InputState.extra1 = ((unsigned short *)this->stages[this->currentStageIndex].inputCursor)[1];
            g_Rw1InputState.extra2 = ((unsigned short *)this->stages[this->currentStageIndex].inputCursor)[2];
            g_Rw1InputState.UpdateRepeatMasks();
            this->currentFps = *this->stages[this->currentStageIndex].fpsCursor;
            this->stages[this->currentStageIndex].inputCursor += 6;
            if ((this->frameCounter % 30) == 0) {
                ++this->stages[this->currentStageIndex].fpsCursor;
            }
        } else {
            g_Rw1InputState.currentButtons = 0;
            g_Rw1InputState.extra1 = 0;
            g_Rw1InputState.extra2 = 0;
        }
        ++this->stages[this->currentStageIndex].frameIndex;
        ++this->frameCounter;
        return 1;
    } else {
        g_Rw1InputState.currentButtons = 0;
        g_Rw1InputState.extra1 = 0;
        g_Rw1InputState.extra2 = 0;
        ++this->frameCounter;
        return 1;
    }
}

int Rw1ReplayManager::OnDraw() {
    if (g_Rw1GameActive == 0) {
        return 1;
    }
    if (this->mode == 0 || this->mode != 1) {
        return 1;
    }
    Rw1Vec3 pos;
    pos.x = 479.0f;
    pos.y = 450.0f;
    pos.z = 0.0f;
    double fps = (double)this->currentFps;
    unsigned int color;
    if (fps < 30.0) {
        color = 0xff5050ffu;
    } else if (fps < 50.0) {
        color = 0xffa0a0ffu;
    } else {
        color = 0xffffffffu;
    }
    g_Rw1AsciiInf->color = color;
    g_Rw1AsciiInf->CreateTextF(&pos, "%3d", (int)this->currentFps);
    g_Rw1AsciiInf->color = 0xffffffffu;
    return 1;
}

} // namespace th128
