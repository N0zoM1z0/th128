#include "SoundMgrWave.hpp"
#include "SoundAnmHelpers.hpp"
#include "CSoundManager.hpp"
#include "CleanCoreWave.hpp"
#include "CleanBatchD.hpp"
#include "DSoundWave.hpp"
#include "GameErrorContext.hpp"
#include "SoundManager.hpp"
#include "SoundUpdateBatch.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "WaveFive.hpp"

#include <new>
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) HRESULT WINAPI DirectSoundCreate8(
    const GUID *, th128::ISmwDirectSound8 **, IUnknown *);

namespace th128 {

extern int g_SaSoundExited; // 0x004DAEB8
static_assert(sizeof(CcwSoundBuffer) == sizeof(SmwSfxSlot), "sound slot extent");
static_assert(sizeof(SmwTrackInfo) == sizeof(DswTrackInfo) &&
    offsetof(SmwTrackInfo, format) == offsetof(DswTrackInfo, format), "shared BGM track record");
static_assert(offsetof(SmwCSoundManager, ds) == offsetof(DswSoundManager, ds), "shared DirectSound owner");
static_assert(offsetof(SubSupervisor, deviceWindow) == 0x60, "BGM thread window binding");

int SmwSoundMgr::Initialize(HWND hwnd) {
    for (int i = 0; i < 0x4c; ++i) {
        SmwSfxSlot *slot = &sfxSlots1988[i];
        slot->field4 = -1;
        SmwSfxTableEntry *t = g_SmwSfxTable;
        while (t != NULL) {
            if (t->id == i)
                break;
            ++t;
        }
        slot->indexC = i;
        slot->tbl8 = t;
    }
    for (int i = 0; i < 12; ++i) {
        playQueue20[i] = -1;
    }

    SmwCSoundManager *manager = new SmwCSoundManager;
    if (manager == NULL)
        manager = NULL;
    csoundMgr10 = manager;
    if (manager->ds != NULL) {
        manager->ds->Release();
        manager->ds = NULL;
    }
    if (FAILED(DirectSoundCreate8(NULL, &manager->ds, NULL)) ||
        FAILED(manager->ds->SetCooperativeLevel(hwnd, 2))) {
        g_GameErrorContext.Log(
            "DirectSound \x83" "I\x83" "u\x83" "W\x83" "F\x83" "N\x83" "g\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xaa\x8e\xb8\x94" "s\x82\xb5\x82\xbd\x82\xe6\r\n");
        if (csoundMgr10 != NULL) {
            delete csoundMgr10;
            csoundMgr10 = NULL;
        }
        return -1;
    }
    reinterpret_cast<CSoundManager *>(manager)->SetPrimaryBufferFormat();
    ds0 = csoundMgr10->ds;

    SmwBufferDesc dsbd;
    WAVEFORMATEX wfx;
    memset(&dsbd, 0, sizeof(dsbd));
    memset(&wfx, 0, sizeof(wfx));
    bgmThread18 = NULL;
    dsbd.dwSize = sizeof(dsbd);
    dsbd.dwFlags = 0x8008;
    dsbd.dwBufferBytes = 0x8000;
    dsbd.lpwfxFormat = &wfx;

    wfx.wFormatTag = 1;
    wfx.nChannels = 2;
    wfx.nSamplesPerSec = 44100;
    wfx.nAvgBytesPerSec = 44100 * 4;
    wfx.nBlockAlign = 4;
    wfx.wBitsPerSample = 16;
    wfx.cbSize = 0;

    if (FAILED(ds0->CreateSoundBuffer(&dsbd, &silentBuf8, NULL))) {
        return -1;
    }
    void *p1, *p2;
    DWORD b1, b2;
    if (FAILED(silentBuf8->Lock(0, 0x8000, &p1, &b1, &p2, &b2, 0))) {
        return -1;
    }
    memset(p1, 0, 0x8000);
    silentBuf8->Unlock(p1, b1, p2, b2);
    silentBuf8->Play(0, 0, 1);

    bgmVol5454 = 100;
    sfxVol5458 = 100;
    SetTimer(hwnd, 0, 250, NULL);
    hwndC = hwnd;

    for (int i = 0; i < 0x4c; ++i) {
        if (g_SaSoundState == 2) {
            return -1;
        }
        CcwSoundBuffer &channel = reinterpret_cast<CcwSoundBuffer &>(g_SmwSoundMgr.sfxSlots1988[i]);
        if (channel.LoadWave(g_SmwWavNames[g_SmwSfxTable[i].wavIdx]) != 0) {
            g_GameErrorContext.Log(
                "error : Sound \x83" "t\x83" "@\x83" "C\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2" " \x83" "f\x81" "[\x83" "^\x82\xf0\x8a" "m\x94" "F %s\r\n",
                g_SmwWavNames[g_SmwSfxTable[i].wavIdx]);
            return -1;
        }
    }
    g_GameErrorContext.Log("DirectSound \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n");
    return 0;
}

void SoundStartupThread()
{
    g_SmwSoundMgr.Initialize(static_cast<HWND>(g_SaSoundArg));
    while (g_SaSoundState == 0)
        Sleep(1);
    g_SaSoundExited = 1;
}

int SmwSoundMgr::Shutdown() {
    if (g_SmwSoundMgr.trackTable1984 != NULL) {
        free(g_SmwSoundMgr.trackTable1984);
        g_SmwSoundMgr.trackTable1984 = NULL;
    }
    for (int i = 0; i < 0x4c; ++i) {
        if (g_SmwSoundMgr.sfxSlots1988[i].buf0 != NULL) {
            g_SmwSoundMgr.sfxSlots1988[i].buf0->Release();
            g_SmwSoundMgr.sfxSlots1988[i].buf0 = NULL;
        }
    }
    for (int i = 0; i < 65; ++i) {
        if (g_SmwSoundMgr.wavBufs20a8[i] != NULL) {
            free(g_SmwSoundMgr.wavBufs20a8[i]);
            g_SmwSoundMgr.wavBufs20a8[i] = NULL;
        }
    }
    if (g_SmwSoundMgr.csoundMgr10 != NULL) {
        KillTimer(g_SmwSoundMgr.hwndC, 1);
        reinterpret_cast<WfSoundManager &>(g_SmwSoundMgr).StopStreamingBgm();
        g_SmwSoundMgr.ds0 = NULL;
        g_SmwSoundMgr.silentBuf8->Stop();
        if (g_SmwSoundMgr.silentBuf8 != NULL) {
            g_SmwSoundMgr.silentBuf8->Release();
            g_SmwSoundMgr.silentBuf8 = NULL;
        }
        if (g_SmwSoundMgr.stream542c != NULL) {
            delete g_SmwSoundMgr.stream542c;
            g_SmwSoundMgr.stream542c = NULL;
        }
        if (g_SmwSoundMgr.csoundMgr10 != NULL) {
            delete g_SmwSoundMgr.csoundMgr10;
            g_SmwSoundMgr.csoundMgr10 = NULL;
        }
        for (int i = 0; i < 16; ++i) {
            if (g_SmwSoundMgr.preloadBuf18c0[i] != NULL) {
                free(g_SmwSoundMgr.preloadBuf18c0[i]);
                g_SmwSoundMgr.preloadBuf18c0[i] = NULL;
            }
        }
    }
    return 0;
}

int SmwSoundMgr::FindTrackIndex(const char *path) {
    char buf[128];
    int idx = 0;
    const char *p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
        if (p == NULL) {
            strcpy(buf, path);
        } else {
            strcpy(buf, p + 1);
        }
    } else {
        strcpy(buf, p + 1);
    }
    while (trackTable1984[idx].name[0] != '\0') {
        if (strcmp(trackTable1984[idx].name, buf) == 0) {
            break;
        }
        ++idx;
    }
    if (trackTable1984[idx].name[0] == '\0') {
        return 0;
    }
    return idx;
}

int SmwSoundMgr::StartStreamingBgm(const char *archive) {
    strcpy(bgmFileName532c, archive);
    if (csoundMgr10 == NULL) {
        return -1;
    }
    if (ds0 == NULL) {
        return -1;
    }
    reinterpret_cast<WfSoundManager &>(*this).StopStreamingBgm();
    SmwTrackInfo *info = trackTable1984;
    DWORD blockAlign = info->format.nBlockAlign;
    DWORD notifySize = (info->format.nSamplesPerSec * blockAlign * 4) >> 4;
    notifyEvent5430 = CreateEventA(NULL, FALSE, FALSE, NULL);
    bgmThread18 = CreateThread(NULL, 0, CbdBgmThreadProc, g_SubSup.deviceWindow, 0, &bgmThreadId14);
    notifySize -= notifySize % blockAlign;
    if (FAILED(reinterpret_cast<DswSoundManager *>(csoundMgr10)->CreateStreamingFromFile(
            &stream542c, bgmFileName532c, 0x10180, g_SmwGuidNull, 16, notifySize, notifyEvent5430,
            reinterpret_cast<DswTrackInfo *>(info)))) {
        return -1;
    }
    return 0;
}

// The critical-section methods receive the supervisor view at base + 8.
static inline SpSupervisor *PreloadSupervisor()
{
    return reinterpret_cast<SpSupervisor *>(reinterpret_cast<unsigned char *>(&g_SubSup) + 8);
}

static_assert(offsetof(SubSupervisor, criticalSections) == 8 + offsetof(SpSupervisor, critSecs810) &&
    offsetof(SubSupervisor, lockDepths) == 8 + offsetof(SpSupervisor, lockDepth930),
    "shared sound supervisor critical-section storage");

int SmwSoundMgr::PreloadBgm(const char *name, int slot) {
    if (g_SmwSoundMgr.preloadBuf18c0[slot] != NULL &&
        strcmp(name, g_SmwSoundMgr.preloadNames432c[slot]) == 0) {
        return 0;
    }
    strcpy(g_SmwSoundMgr.preloadNames432c[slot], name);
    if ((g_SubSup.flags208 & 0x10) == 0 || g_SmwSoundMgr.csoundMgr10 == NULL) {
        return 0;
    }
    if (g_SmwSoundMgr.preloadBuf18c0[slot] != NULL) {
        free(g_SmwSoundMgr.preloadBuf18c0[slot]);
        g_SmwSoundMgr.preloadBuf18c0[slot] = NULL;
    }
    SoundDebugLog("Streming BGM PreLoad %d\r\n", slot);
    if (g_SubSup.supFlags & 0x8000) {
        EnterCriticalSection(&g_SubSup.criticalSections[2]);
        ++g_SubSup.lockDepths[2];
    }
    HANDLE h = CreateFileA(g_SmwSoundMgr.bgmFileName532c, GENERIC_READ, FILE_SHARE_READ, NULL,
                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN | FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        SoundDebugLog("error : bgmfile is not find %s\r\n", g_SmwSoundMgr.bgmFileName532c);
        if (g_SubSup.supFlags & 0x8000) {
            LeaveCriticalSection(&g_SubSup.criticalSections[2]);
            --g_SubSup.lockDepths[2];
        }
        return -1;
    }
    int idx = g_SmwSoundMgr.FindTrackIndex(name);
    SetFilePointer(h, g_SmwSoundMgr.trackTable1984[idx].dataOffset, NULL, FILE_BEGIN);
    unsigned char *buf = (unsigned char *)malloc(g_SmwSoundMgr.trackTable1984[idx].preloadSize);
    if (buf == NULL) {
        CloseHandle(h);
        SoundDebugLog("error : bgmfile is not find %s\r\n", g_SmwSoundMgr.bgmFileName532c);
        PreloadSupervisor()->UnlockCritSec(2);
        return -1;
    }
    DWORD bytesRead;
    ReadFile(h, buf, g_SmwSoundMgr.trackTable1984[idx].preloadSize, &bytesRead, NULL);
    CloseHandle(h);
    PreloadSupervisor()->UnlockCritSec(2);
    SmwTrackInfo *info = &g_SmwSoundMgr.trackTable1984[idx];
    g_SmwSoundMgr.preloadTrack1880[slot] = info;
    g_SmwSoundMgr.preloadBuf18c0[slot] = buf;
    g_SmwSoundMgr.preloadData1900[slot] = buf;
    g_SmwSoundMgr.preloadSize1940[slot] = info->preloadSize;
    return 0;
}

int SmwSoundMgr::LoadPreloadedBgm(int slot) {
    if (g_SmwSoundMgr.csoundMgr10 == NULL) {
        return -1;
    }
    if (g_SubSup.bgmEnabled == 0) {
        return -1;
    }
    if (g_SmwSoundMgr.ds0 == NULL) {
        return -1;
    }
    if ((g_SubSup.flags208 & 0x10) == 0) {
        return g_SmwSoundMgr.OpenBgmByName(g_SmwSoundMgr.preloadNames432c[slot]);
    }
    if (g_SmwSoundMgr.preloadBuf18c0[slot] == NULL) {
        return -1;
    }
    SoundDebugLog("Streming BGM Load no %d\r\n", slot);
    SmwTrackInfo *info = g_SmwSoundMgr.preloadTrack1880[slot];
    DWORD blockAlign = info->format.nBlockAlign;
    DWORD notifySize = (info->format.nSamplesPerSec * blockAlign * 4) >> 4;
    g_SmwSoundMgr.notifyEvent5430 = CreateEventA(NULL, FALSE, FALSE, NULL);
    g_SmwSoundMgr.bgmThread18 = CreateThread(NULL, 0, CbdBgmThreadProc,
        g_SubSup.deviceWindow, 0, &g_SmwSoundMgr.bgmThreadId14);
    notifySize -= notifySize % blockAlign;
    DswSoundManager *device = reinterpret_cast<DswSoundManager *>(g_SmwSoundMgr.csoundMgr10);
    if (FAILED(device->CreateStreamingFromMemory(
            &g_SmwSoundMgr.stream542c,
            g_SmwSoundMgr.preloadData1900[slot],
            g_SmwSoundMgr.preloadSize1940[slot],
            reinterpret_cast<DswTrackInfo *>(g_SmwSoundMgr.preloadTrack1880[slot]),
            0x10180, g_SmwGuidNull, 16, notifySize, g_SmwSoundMgr.notifyEvent5430))) {
        return -1;
    }
    g_SmwSoundMgr.curPreloadSlot1980 = slot;
    return 0;
}

} // namespace th128
