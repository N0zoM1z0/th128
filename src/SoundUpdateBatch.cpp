#include "SoundUpdateBatch.hpp"

#include "CSoundManager.hpp"
#include "DSoundWave.hpp"
#include "DirectSoundStream.hpp"
#include "SoundIoWave.hpp"
#include "SoundManager.hpp"
#include "SoundMgrWave.hpp"
#include "SoundStreamPlay.hpp"
#include "SoundStreamResume.hpp"
#include "WaveFive.hpp"
#include "ZeroCallMedium12.hpp"

#include <stddef.h>

SubSupervisor g_SubSup;

namespace th128 {

SmwSoundMgr g_SmwSoundMgr;

static_assert(offsetof(SmwSoundMgr, bgmThreadId14) == offsetof(WfSoundManager, threadId) &&
    offsetof(SmwSoundMgr, bgmThread18) == offsetof(WfSoundManager, threadHandle) &&
    offsetof(SmwSoundMgr, stream542c) == offsetof(WfSoundManager, stream) &&
    offsetof(SmwSoundMgr, notifyEvent5430) == offsetof(WfSoundManager, notifyEvent),
    "shared streaming sound state");
static_assert(sizeof(SmwTrackInfo) == 0x34 && sizeof(BgmTrackInfoStream) == 0x34 &&
    offsetof(SmwSoundMgr, trackTable1984) == 0x1984, "shared BGM track table");
static_assert(sizeof(DswStreamingSound) == sizeof(CStreamingSound) &&
    offsetof(DswStreamingSound, waveFile) == offsetof(CStreamingSound, waveFile) &&
    offsetof(DswStreamingSound, unused78) == offsetof(CStreamingSound, unused78),
    "stream layout shared by creation and queue playback");
static_assert(sizeof(SmwSfxSlot) == 0x18 && sizeof(Zc12SfxChan) == 0x14 &&
    sizeof(SmwBgmCommand) == 0x10c &&
    offsetof(SmwSoundMgr, sfxQueuePan) == 0x80 &&
    offsetof(SmwSoundMgr, sfxSlots1988) == 0x1988 &&
    offsetof(SmwSoundMgr, wavBufs20a8) == 0x20a8 &&
    offsetof(SmwSoundMgr, cmds) == 0x21ac &&
    offsetof(SmwSoundMgr, preloadNames432c) == 0x432c,
    "sound queue banks, channel slots, and BGM commands");

namespace {
inline CStreamingSound *ActiveStream(const SmwSoundMgr &sound)
{
    return reinterpret_cast<CStreamingSound *>(sound.stream542c);
}
}

int SmwSoundMgr::Update() {
    SmwSoundMgr &sound = g_SmwSoundMgr;
    if (g_SubSup.supFlags & 0x8000) {
        EnterCriticalSection(&g_SubSup.criticalSections[11]);
        ++g_SubSup.lockDepths[11];
    }

    if (sound.csoundMgr10 == 0) {
        if (g_SubSup.supFlags & 0x8000) {
            LeaveCriticalSection(&g_SubSup.criticalSections[11]);
            --g_SubSup.lockDepths[11];
        }
        return 0;
    }

    SmwBgmCommand *cmd = &sound.cmds[0];
    int repeat;
    do {
        repeat = 0;
        switch (cmd->type) {
        case 8:
            if (sound.stream542c != 0) {
                reinterpret_cast<CSoundView *>(ActiveStream(sound))->SetVolume(sound.bgmVol5454);
            }
            goto dequeue;
        case 1:
            if (g_SubSup.flags208 & 0x10) {
                if (cmd->state != 0) {
                    goto inc_state;
                }
                reinterpret_cast<WfSoundManager &>(sound).StopStreamingBgm();
                sound.PreloadBgm(cmd->param, cmd->name);
                repeat = 1;
            } else {
                sound.PreloadBgm(cmd->param, cmd->name);
                repeat = 1;
            }
            goto dequeue;
        case 2:
            if ((g_SubSup.flags208 & 0x10) && cmd->param >= 0) {
                if (cmd->state == 0) {
                    if (sound.LoadPreloadedBgm(cmd->param) != 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 2) {
                    CStreamingSound *bgm = ActiveStream(sound);
                    if (bgm != 0 && bgm->ResetStream() < 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 5) {
                    CStreamingSound *bgm = ActiveStream(sound);
                    IDirectSoundBufferFullView *buffer = reinterpret_cast<CSoundView *>(bgm)->GetBuffer0();
                    int flag = (bgm->waveFile->trackInfo->dataSize != 0) ? 1 : 0;
                    cmd->param = flag;
                    if (reinterpret_cast<SiwSound *>(ActiveStream(sound))->FillBufferWithSound(
                            reinterpret_cast<SiwDsBuffer *>(buffer), flag) < 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 7) {
                    reinterpret_cast<SoundPlayView *>(ActiveStream(sound))->Play();
                } else if (cmd->state >= 20) {
                    goto dequeue;
                }
                ++cmd->state;
                goto after_switch;
            } else {
                CStreamingSound *bgm = ActiveStream(sound);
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
                    const char *name = (cmd->param >= 0) ? sound.preloadNames432c[cmd->param] : cmd->name;
                    int idx = sound.FindTrackIndex(name);
                    ActiveStream(sound)->waveFile->ReopenTrack(
                        reinterpret_cast<BgmTrackInfoStream *>(&sound.trackTable1984[idx]), 0);
                } else if (cmd->state == 3) {
                    IDirectSoundBufferFullView *buffer = reinterpret_cast<CSoundView *>(bgm)->GetBuffer0();
                    bgm->ResetStream();
                    int flag = (ActiveStream(sound)->waveFile->trackInfo->dataSize != 0) ? 1 : 0;
                    cmd->param = flag;
                    if (reinterpret_cast<SiwSound *>(ActiveStream(sound))->FillBufferWithSound(
                            reinterpret_cast<SiwDsBuffer *>(buffer), flag) < 0) {
                        goto dequeue;
                    }
                } else if (cmd->state == 4) {
                    reinterpret_cast<SoundPlayView *>(bgm)->Play();
                } else if (cmd->state >= 7) {
                    goto dequeue;
                }
                ++cmd->state;
                goto after_switch;
            }
        case 4:
            if (sound.stream542c == 0) {
                goto dequeue;
            }
            if (cmd->state == 0) {
                ActiveStream(sound)->Stop(1);
                goto inc_state;
            }
            if (cmd->state == 1) {
                if (sound.bgmThread18 == 0) {
                    goto dequeue;
                }
                PostThreadMessageA(sound.bgmThreadId14, 0x12, 0, 0);
                goto inc_state;
            }
            if (cmd->state == 2) {
                if (WaitForSingleObject(sound.bgmThread18, 0x100) != 0) {
                    PostThreadMessageA(sound.bgmThreadId14, 0x12, 0, 0);
                    --cmd->state;
                } else {
                    sound.bgmThread18 = 0;
                }
                goto inc_state;
            }
            if (cmd->state == 3) {
                CloseHandle(sound.bgmThread18);
                CloseHandle(sound.notifyEvent5430);
                sound.bgmThread18 = 0;
                if (sound.stream542c != 0) {
                    delete sound.stream542c;
                }
                sound.stream542c = 0;
                goto inc_state;
            }
            if (cmd->state == 10) {
                goto dequeue;
            }
            goto inc_state;
        case 3:
            if (sound.stream542c == 0) {
                goto dequeue;
            }
            if (cmd->state == 0) {
                ActiveStream(sound)->Stop(1);
                goto inc_state;
            }
            if (cmd->state == 1) {
                goto dequeue;
            }
            goto inc_state;
        case 5: {
            SoundDebugLog("Sound : Fade Out Stage %d\r\n", cmd->param);
            CStreamingSound *bgm = ActiveStream(sound);
            if (bgm != 0) {
                bgm->fadeMode = 1;
                const float secs = (float)cmd->param;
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
            if (ActiveStream(sound)->unused78 != 0) {
                goto after_switch;
            }
            reinterpret_cast<CSoundView *>(ActiveStream(sound))->Pause();
            goto dequeue;
        case 7:
            if (g_SubSup.bgmEnabled != 1) {
                goto dequeue;
            }
            if (ActiveStream(sound)->unused78 != 0) {
                goto after_switch;
            }
            reinterpret_cast<SoundResumeView *>(ActiveStream(sound))->ResumePaused();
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
            SmwBgmCommand *destination = cmd;
            ++cmd;
            *destination = *cmd;
        }
    } while (repeat != 0);

    after_switch:

    if (g_SubSup.sfxEnabled != 0) {
        int (*pan)[128] = sound.sfxQueuePan;
        int *count = sound.playQueue20 + SfxQueueCapacity;
        // The i386 queue orders the native bank addresses as signed words.
        do {
            int &queuedId = count[-SfxQueueCapacity];
            int id = queuedId;
            if (id < 0) {
                break;
            }
            int cnt = *count;
            queuedId = -1;
            if (cnt < 0) {
                SmwSfxSlot *slot = &sound.sfxSlots1988[id];
                slot->playing = 0;
                ISmwBuffer *buf = slot->buf0;
                if (buf != 0) {
                    DWORD status;
                    buf->GetStatus(&status);
                    slot->playing = status & 1;
                    slot->buf0->Stop();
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
                    if (*count > 0) {
                        sum /= cnt;
                    }
                }
                Zc12SfxChan *slot = reinterpret_cast<Zc12SfxChan *>(&sound.sfxSlots1988[id]);
                *count = 0;
                Zc12PlaySfxChannel(slot, sum);
            }
            ++pan;
            ++count;
        } while (reinterpret_cast<LONG_PTR>(count) <
                 reinterpret_cast<LONG_PTR>(sound.playQueue20 + 2 * SfxQueueCapacity));
    }

    if (g_SubSup.supFlags & 0x8000) {
        LeaveCriticalSection(&g_SubSup.criticalSections[11]);
        --g_SubSup.lockDepths[11];
    }
    return sound.cmds[0].type;
}

} // namespace th128
