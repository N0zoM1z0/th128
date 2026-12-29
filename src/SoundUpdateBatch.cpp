#include "SoundUpdateBatch.hpp"

#include "CSoundManager.hpp"
#include "DirectSoundStream.hpp"
#include "SoundIoWave.hpp"
#include "SoundManager.hpp"
#include "SoundMgrWave.hpp"
#include "SoundStreamPlay.hpp"
#include "SoundStreamResume.hpp"
#include "WaveFive.hpp"
#include "ZeroCallMedium12.hpp"

#include <stddef.h>

static_assert(offsetof(SubSoundManager, threadId) == offsetof(th128::WfSoundManager, threadId) &&
    offsetof(SubSoundManager, threadHandle) == offsetof(th128::WfSoundManager, threadHandle) &&
    offsetof(SubSoundManager, bgm) == offsetof(th128::WfSoundManager, stream) &&
    offsetof(SubSoundManager, bgmEvent) == offsetof(th128::WfSoundManager, notifyEvent),
    "shared streaming sound state");
static_assert(offsetof(SubSoundManager, trackTable) == offsetof(th128::SmwSoundMgr, trackTable1984) &&
    sizeof(th128::SmwTrackInfo) == 0x34 && sizeof(BgmTrackInfoStream) == 0x34,
    "shared BGM track table and entry stride");
static_assert(sizeof(SubSfxSlot) == 0x18 && sizeof(Zc12SfxChan) == 0x14 &&
    offsetof(SubSoundManager, wavBuffers) == offsetof(th128::SmwSoundMgr, wavBufs20a8) &&
    offsetof(SubSoundManager, cmds) == 0x21ac,
    "SFX slot stride, followed by WAV buffers and BGM commands");

SubSupervisor g_SubSup;
SubSoundManager g_SubSoundMgr;

int SubSoundManager::Update() {
    if (g_SubSup.supFlags & 0x8000) {
        EnterCriticalSection(&g_SubSup.soundCs);
        ++g_SubSup.soundCsDepth;
    }

    if (g_SubSoundMgr.threadActive == 0) {
        if (g_SubSup.supFlags & 0x8000) {
            LeaveCriticalSection(&g_SubSup.soundCs);
            --g_SubSup.soundCsDepth;
        }
        return 0;
    }

    SubSoundCmd *cmd = &g_SubSoundMgr.cmds[0];
    int repeat;
    do {
        repeat = 0;
        switch (cmd->type) {
        case 8:
            if (g_SubSoundMgr.bgm != 0) {
                reinterpret_cast<CSoundView *>(g_SubSoundMgr.bgm)->SetVolume(g_SubSoundMgr.bgmVol);
            }
            goto dequeue;
        case 1:
            if (g_SubSup.flags208 & 0x10) {
                if (cmd->state != 0) {
                    goto inc_state;
                }
                reinterpret_cast<th128::WfSoundManager &>(g_SubSoundMgr).StopStreamingBgm();
                SubLoadBgm(cmd->name, cmd->param);
                repeat = 1;
            } else {
                SubLoadBgm(cmd->name, cmd->param);
                repeat = 1;
            }
            goto dequeue;
        case 2:
            if ((g_SubSup.flags208 & 0x10) && cmd->param >= 0) {
                if (cmd->state == 0) {
                    if (SubCheck4580c0() != 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 2) {
                    CStreamingSound *bgm = g_SubSoundMgr.bgm;
                    if (bgm != 0 && bgm->ResetStream() < 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 5) {
                    CStreamingSound *bgm = g_SubSoundMgr.bgm;
                    IDirectSoundBufferFullView *buffer = reinterpret_cast<CSoundView *>(bgm)->GetBuffer0();
                    int flag = (bgm->waveFile->trackInfo->dataSize != 0) ? 1 : 0;
                    cmd->param = flag;
                    if (reinterpret_cast<th128::SiwSound *>(g_SubSoundMgr.bgm)->FillBufferWithSound(
                            reinterpret_cast<th128::SiwDsBuffer *>(buffer), flag) < 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 7) {
                    reinterpret_cast<th128::SoundPlayView *>(g_SubSoundMgr.bgm)->Play();
                } else if (cmd->state >= 20) {
                    goto dequeue;
                }
                ++cmd->state;
                goto after_switch;
            } else {
                CStreamingSound *bgm = g_SubSoundMgr.bgm;
                if (bgm == 0) {
                    goto dequeue;
                }
                if (cmd->state == 0) {
                    bgm->Stop(0);
                } else if (cmd->state == 1) {
                    if (bgm->unused78 != 0) {
                        goto after_switch;
                    }
                    bgm->RecreateBuffers();
                } else if (cmd->state == 2) {
                    const char *name = (cmd->param >= 0) ? g_SubSoundMgr.bgmNames[cmd->param] : cmd->name;
                    int idx = reinterpret_cast<th128::SmwSoundMgr &>(g_SubSoundMgr).FindTrackIndex(name);
                    g_SubSoundMgr.bgm->waveFile->ReopenTrack(
                        reinterpret_cast<BgmTrackInfoStream *>(&g_SubSoundMgr.trackTable[idx]), 0);
                } else if (cmd->state == 3) {
                    IDirectSoundBufferFullView *buffer = reinterpret_cast<CSoundView *>(bgm)->GetBuffer0();
                    bgm->ResetStream();
                    int flag = (g_SubSoundMgr.bgm->waveFile->trackInfo->dataSize != 0) ? 1 : 0;
                    cmd->param = flag;
                    if (reinterpret_cast<th128::SiwSound *>(g_SubSoundMgr.bgm)->FillBufferWithSound(
                            reinterpret_cast<th128::SiwDsBuffer *>(buffer), flag) < 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 4) {
                    reinterpret_cast<th128::SoundPlayView *>(bgm)->Play();
                } else if (cmd->state >= 7) {
                    goto dequeue;
                }
                ++cmd->state;
                goto after_switch;
            }
        case 4:
            if (g_SubSoundMgr.bgm == 0) {
                goto dequeue;
            }
            if (cmd->state == 0) {
                g_SubSoundMgr.bgm->Stop(1);
                goto inc_state;
            }
            if (cmd->state == 1) {
                if (g_SubSoundMgr.threadHandle == 0) {
                    goto dequeue;
                }
                PostThreadMessageA(g_SubSoundMgr.threadId, 0x12, 0, 0);
                goto inc_state;
            }
            if (cmd->state == 2) {
                if (WaitForSingleObject(g_SubSoundMgr.threadHandle, 0x100) != 0) {
                    PostThreadMessageA(g_SubSoundMgr.threadId, 0x12, 0, 0);
                    --cmd->state;
                } else {
                    g_SubSoundMgr.threadHandle = 0;
                }
                goto inc_state;
            }
            if (cmd->state == 3) {
                CloseHandle(g_SubSoundMgr.threadHandle);
                CloseHandle(g_SubSoundMgr.bgmEvent);
                g_SubSoundMgr.threadHandle = 0;
                if (g_SubSoundMgr.bgm != 0) {
                    delete g_SubSoundMgr.bgm;
                }
                g_SubSoundMgr.bgm = 0;
                goto inc_state;
            }
            if (cmd->state == 10) {
                goto dequeue;
            }
            goto inc_state;
        case 3:
            if (g_SubSoundMgr.bgm == 0) {
                goto dequeue;
            }
            if (cmd->state == 0) {
                g_SubSoundMgr.bgm->Stop(1);
                goto inc_state;
            }
            if (cmd->state == 1) {
                goto dequeue;
            }
            goto inc_state;
        case 5: {
            SoundDebugLog("Sound : Fade Out Stage %d\r\n", cmd->param);
            float secs = (float)cmd->param;
            CStreamingSound *bgm = g_SubSoundMgr.bgm;
            if (bgm != 0) {
                bgm->fadeMode = 1;
                int frames = (int)((double)secs * 60.0);
                bgm->fadeRemaining = frames;
                bgm->fadeTotal = frames;
            }
            goto dequeue;
        }
        case 6:
            if (g_SubSup.bgmEnabled != 1) {
                goto dequeue;
            }
            if (g_SubSoundMgr.bgm->unused78 != 0) {
                goto after_switch;
            }
            reinterpret_cast<CSoundView *>(g_SubSoundMgr.bgm)->Pause();
            goto dequeue;
        case 7:
            if (g_SubSup.bgmEnabled != 1) {
                goto dequeue;
            }
            if (g_SubSoundMgr.bgm->unused78 != 0) {
                goto after_switch;
            }
            reinterpret_cast<th128::SoundResumeView *>(g_SubSoundMgr.bgm)->ResumePaused();
            goto dequeue;
        default:
            goto after_switch;
        }

    inc_state:
        ++cmd->state;
        break;

    dequeue:
        for (int i = 0; i < 31; ++i) {
            if (cmd->type == 0) {
                break;
            }
            *cmd = cmd[1];
            ++cmd;
        }
    } while (repeat != 0);

    after_switch:

    if (g_SubSup.sfxEnabled != 0) {
        int (*pan)[128] = g_SubSoundMgr.sfxQueuePan;
        int *count = g_SubSoundMgr.sfxQueue + SfxQueueCapacity;
        do {
            int &queuedId = count[-SfxQueueCapacity];
            int id = queuedId;
            if (id < 0) {
                break;
            }
            int cnt = *count;
            queuedId = -1;
            if (cnt < 0) {
                SubSfxSlot *slot = &g_SubSoundMgr.sfxSlots[id];
                slot->playing = 0;
                SubDsBuffer *buf = slot->buf;
                if (buf != 0) {
                    DWORD status;
                    buf->vtbl->GetStatus(buf, &status);
                    slot->playing = status & 1;
                    slot->buf->vtbl->Stop(slot->buf);
                }
                *count = 0;
            } else {
                int sum = 0;
                if (cnt > 0) {
                    int *p = *pan;
                    int n = cnt;
                    do {
                        sum += *p++;
                        --n;
                    } while (n != 0);
                    if (cnt > 0) {
                        sum /= cnt;
                    }
                }
                Zc12SfxChan *slot = reinterpret_cast<Zc12SfxChan *>(&g_SubSoundMgr.sfxSlots[id]);
                *count = 0;
                Zc12PlaySfxChannel(slot, sum);
            }
            ++pan;
            ++count;
        } while (count < g_SubSoundMgr.sfxQueue + 2 * SfxQueueCapacity);
    }

    if (g_SubSup.supFlags & 0x8000) {
        LeaveCriticalSection(&g_SubSup.soundCs);
        --g_SubSup.soundCsDepth;
    }
    return g_SubSoundMgr.cmds[0].type;
}
