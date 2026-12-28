#include "GameWindowState.hpp"
#include "Win32SysWave.hpp"
#include "CleanBatchJ.hpp"
#include "CleanSmallWaveD.hpp"
#include "GameErrorContext.hpp"
#include "MotherPauseWave.hpp"
#include "Supervisor.hpp"
#include "SupervisorPauseHelpers.hpp"

#define DIRECTINPUT_VERSION 0x0800
// Keep the dllimport declaration, not the SDK's thunk-call prototype.
#define DirectInput8Create DirectInput8CreateSdkPrototype
#include <dinput.h>
#undef DirectInput8Create

#include <direct.h>
#include <new>
#include <objbase.h>
#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) HRESULT __stdcall DirectInput8Create(
    HINSTANCE hinst, DWORD dwVersion, const IID &riidltf, LPVOID *ppvOut, LPUNKNOWN punkOuter);

namespace th128 {


typedef HRESULT (WINAPI *WswDwmEnableCompositionFn)(UINT);

HRESULT WswSoundBuffer::Stop() {
    typedef HRESULT (__stdcall *Fn)(WswSoundBuffer *);
    return ((Fn)vtable[18])(this);
}

ULONG WswDirectInput::Release() {
    typedef ULONG (__stdcall *Fn)(WswDirectInput *);
    return ((Fn)vtable[2])(this);
}

inline HRESULT WswDirectInput::CreateDevice(const GUID &guid, WswDirectInputDevice **dev, void *outer) {
    typedef HRESULT (__stdcall *Fn)(WswDirectInput *, const GUID &, WswDirectInputDevice **, void *);
    return ((Fn)vtable[3])(this, guid, dev, outer);
}

inline HRESULT WswDirectInput::EnumDevices(DWORD devType, void *cb, void *ref, DWORD flags) {
    typedef HRESULT (__stdcall *Fn)(WswDirectInput *, DWORD, void *, void *, DWORD);
    return ((Fn)vtable[4])(this, devType, cb, ref, flags);
}

inline ULONG WswDirectInputDevice::Release() {
    typedef ULONG (__stdcall *Fn)(WswDirectInputDevice *);
    return ((Fn)vtable[2])(this);
}

inline HRESULT WswDirectInputDevice::GetCapabilities(void *caps) {
    typedef HRESULT (__stdcall *Fn)(WswDirectInputDevice *, void *);
    return ((Fn)vtable[3])(this, caps);
}

inline HRESULT WswDirectInputDevice::EnumObjects(void *cb, void *ref, DWORD flags) {
    typedef HRESULT (__stdcall *Fn)(WswDirectInputDevice *, void *, void *, DWORD);
    return ((Fn)vtable[4])(this, cb, ref, flags);
}

inline HRESULT WswDirectInputDevice::Acquire() {
    typedef HRESULT (__stdcall *Fn)(WswDirectInputDevice *);
    return ((Fn)vtable[7])(this);
}

inline HRESULT WswDirectInputDevice::SetDataFormat(const void *fmt) {
    typedef HRESULT (__stdcall *Fn)(WswDirectInputDevice *, const void *);
    return ((Fn)vtable[11])(this, fmt);
}

inline HRESULT WswDirectInputDevice::SetCooperativeLevel(HWND hwnd, DWORD flags) {
    typedef HRESULT (__stdcall *Fn)(WswDirectInputDevice *, HWND, DWORD);
    return ((Fn)vtable[13])(this, hwnd, flags);
}

void WswBgmFadeUpdate() {
    if (g_WswBgmView == NULL) {
        return;
    }
    if (g_WswBgmView->fadeMode == 1) {
        if (--g_WswBgmView->fadeCur <= 0) {
            g_WswBgmView->fadeMode = 0;
            g_WswBgmView->buffers[0]->Stop();
        } else {
            g_WswBgmView->SetVolume(g_WswBgmView->fadeCur * 5000 / g_WswBgmView->fadeTotal - 5000);
        }
    }
    if (g_WswBgmView->fadeMode == 2) {
        if (--g_WswBgmView->fadeCur <= 0) {
            g_WswBgmView->fadeMode = 0;
        } else {
            g_WswBgmView->SetVolume(g_WswBgmView->fadeCur * -5000 / g_WswBgmView->fadeTotal);
        }
    }
    if (g_WswBgmView->fadeMode == 4) {
        if (--g_WswBgmView->fadeCur <= 0) {
            g_WswBgmView->fadeMode = 0;
        } else {
            g_WswBgmView->SetVolume(g_WswBgmView->fadeCur * 1000 / g_WswBgmView->fadeTotal - 1000);
        }
    }
    if (g_WswBgmView->fadeMode == 3) {
        if (--g_WswBgmView->fadeCur <= 0) {
            g_WswBgmView->fadeMode = 0;
        } else {
            g_WswBgmView->SetVolume(g_WswBgmView->fadeCur * -1000 / g_WswBgmView->fadeTotal);
        }
    }
}

unsigned char *__stdcall WswEncryptBlocks(unsigned char *data, int size, unsigned char key,
                                          unsigned char step, int block, int limit) {
    int tail = size % block < block / 4 ? size % block : 0;
    int length = size;
    if (limit <= size) {
        length = limit;
    }
    unsigned char *out = data;
    unsigned char *temp = (unsigned char *)malloc(length);
    unsigned char *in = temp;
    if (temp == NULL) {
        return data;
    }
    size -= (size & 1) + tail;
    memcpy(temp, data, length);
    while (size > 0 && limit > 0) {
        if (size < block) {
            block = size;
        }
        unsigned char *end = in + block;
        unsigned char *p = end - 1;
        for (int i = (block + 1) / 2; i > 0; --i) {
            *out = *p ^ key;
            key += step;
            p -= 2;
            ++out;
        }
        p = end - 2;
        for (int i = block / 2; i > 0; --i) {
            *out = *p ^ key;
            key += step;
            p -= 2;
            ++out;
        }
        limit -= block;
        size -= block;
        in = end;
    }
    free(temp);
    return data;
}

bool WswTextImage::DrawOutlinedText(int x, int y, COLORREF color, COLORREF outlineColor,
                                    HFONT font, const char *text) {
    if (text == NULL) {
        return false;
    }
    int w = this->width;
    int h = this->height;
    HDC dc = this->hdc;
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    if (outlineColor != (COLORREF)-1) {
        SetTextColor(dc, outlineColor);
        RECT r0 = { x, y, x + w - 2, y + h - 2 };
        DrawTextA(dc, text, -1, &r0, 0);
        RECT rects[5] = {
            { x + 2, y,     x + w + 2, y + h     },
            { x + 1, y + 2, x + w + 1, y + h + 2 },
            { x + 2, y,     x + w + 2, y + h     },
            { x,     y + 2, x + w,     y + h + 2 },
            { x + 2, y + 2, x + w + 2, y + h + 2 },
        };
        for (int i = 0; i < 5; ++i) {
            DrawTextA(dc, text, -1, &rects[i], 0);
        }
    }
    SetTextColor(dc, color);
    RECT rMain = { x + 1, y + 1, x + w + 1, y + h + 1 };
    DrawTextA(dc, text, -1, &rMain, 0);
    SelectObject(dc, oldFont);
    return true;
}

} // namespace th128

void GameWindowState::InitSystemPathsAndDwm() {
    using namespace th128;
    SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_GameWindow.savedScreenSave, 0);
    SystemParametersInfoA(SPI_GETLOWPOWERACTIVE, 0, &g_GameWindow.savedLowPower, 0);
    SystemParametersInfoA(SPI_GETPOWEROFFACTIVE, 0, &g_GameWindow.savedPowerOff, 0);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, 0, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, 0, NULL, SPIF_SENDCHANGE);
    QueryPerformanceFrequency(&g_GameWindow.clockFrequency);
    QueryPerformanceCounter(&g_GameWindow.clockStart);
    GetEnvironmentVariableA("APPDATA", this->appDataPath, 0x1000);
    if (this->appDataPath[0] != '\0') {
        strcat(this->appDataPath, "\\ShanghaiAlice");
        _mkdir(g_GameWindow.appDataPath);
        strcat(this->appDataPath, "\\th128");
        _mkdir(g_GameWindow.appDataPath);
        strcat(this->appDataPath, "\\");
        WswLog("%d\n", this->appDataPath);
    }
    if (GetModuleFileNameA(NULL, this->modulePath, 0x1000) != 0) {
        char *p = strrchr(this->modulePath, '\\');
        if (p != NULL) {
            *p = '\0';
        }
        WswLog("%d\n", this->modulePath);
    }
    _chdir(this->appDataPath);
    _mkdir("replay");
    _chdir(this->modulePath);
    HMODULE hDwm = LoadLibraryA("dwmapi.dll");
    if (hDwm != NULL) {
        WswDwmEnableCompositionFn fn =
            (WswDwmEnableCompositionFn)GetProcAddress(hDwm, "DwmEnableComposition");
        if (fn != NULL) {
            fn(0);
        }
    }
}

namespace th128 {

int WswResolveShortcut(const char *lnkPath, char *outPath, int maxLen) {
    if (outPath == NULL) {
        return 0;
    }
    int result = 0;
    CoInitialize(NULL);
    WswShellLink *shellLink;
    if (SUCCEEDED(CoCreateInstance(g_WswCLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
                                   g_WswIID_IShellLinkA, (void **)&shellLink))) {
        WswPersistFile *persistFile;
        if (SUCCEEDED(shellLink->QueryInterface(g_WswIID_IPersistFile, (void **)&persistFile))) {
            wchar_t *widePath = new wchar_t[maxLen];
            MultiByteToWideChar(CP_ACP, 0, lnkPath, -1, widePath, maxLen);
            if (SUCCEEDED(persistFile->Load(widePath, STGM_READ))) {
                WIN32_FIND_DATAA findData;
                if (SUCCEEDED(shellLink->GetPath(outPath, maxLen, &findData, 0))) {
                    result = 1;
                }
            }
            delete widePath;
            persistFile->Release();
        }
        shellLink->Release();
    }
    CoUninitialize();
    return result;
}

int WswCheckShortcutLaunch() {
    STARTUPINFOA si;
    si.cb = sizeof(si);
    memset(&si.lpReserved, 0, sizeof(si) - 4);
    char exePath[261];
    char titleBuf[261];
    GetModuleFileNameA(NULL, exePath, 261);
    GetConsoleTitleA(titleBuf, 261);
    GetStartupInfoA(&si);
    if (si.lpTitle != NULL) {
        char *dot = strrchr(si.lpTitle, '.');
        if (WswFileExists(si.lpTitle) && dot != NULL) {
            if (_stricmp(dot, ".lnk") == 0) {
                do {
                    WswResolveShortcut(si.lpTitle, titleBuf, MAX_PATH);
                } while (_stricmp(strrchr(titleBuf, '.'), ".lnk") == 0);
            } else {
                strcpy(titleBuf, si.lpTitle);
            }
            if (strcmp(exePath, titleBuf) != 0) {
                g_WswFlags &= ~0x40;
                g_WswLaunchedFromShortcut = 1;
                return g_WswGlobal4db7e8 != 0 ? 0 : -1;
            }
        }
        g_WswFlags |= 0x40;
    }
    return g_WswGlobal4db7e8 != 0 ? 0 : -1;
}

static __forceinline void WswCutChainElem(WswChainElem *elem) {
    if (elem != NULL) {
        WswChain *chain = g_WswChain;
        if (g_WswFlags & 0x8000) {
            EnterCriticalSection(&g_WswCritSec);
            ++g_WswCritDepth;
        }
        chain->Cut(elem);
        if (g_WswFlags & 0x8000) {
            LeaveCriticalSection(&g_WswCritSec);
            --g_WswCritDepth;
        }
    }
}

WswReplayManager::~WswReplayManager() {
    operator delete(this->f18);
    for (int i = 0; i < 17; ++i) {
        this->FreeStageChunks(i);
    }
    operator delete(this->f1c);
    this->f1c = NULL;
    for (int i = 0; i < 17; ++i) {
        operator delete(this->f20[i]);
        this->f20[i] = NULL;
    }
    WswCutChainElem(this->calcElem);
    WswCutChainElem(this->extraElem);
    WswCutChainElem(this->drawElem);
    if (this == g_WswReplayMgr) {
        g_WswReplayMgr = NULL;
    }
}

int WswInputSupervisor::InitDirectInput() {
    const HINSTANCE instance = g_GameWindow.instance;
    if (this->flags200 & 8) {
        return -1;
    }
    if (FAILED(DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8A,
                                  (void **)&this->dinput, NULL))) {
        this->dinput = NULL;
        g_GameErrorContext.Log("DirectInput \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
        return -1;
    }
    if (FAILED(this->dinput->CreateDevice(GUID_SysKeyboard, &this->keyboard, NULL))) {
        if (this->dinput != NULL) {
            reinterpret_cast<IDirectInput8A *>(this->dinput)->Release();
            this->dinput = NULL;
        }
        g_GameErrorContext.Log("DirectInput \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
        return -1;
    }
    if (FAILED(this->keyboard->SetDataFormat(&c_dfDIKeyboard))) {
        if (this->keyboard != NULL) {
            this->keyboard->Release();
            this->keyboard = NULL;
        }
        if (this->dinput != NULL) {
            reinterpret_cast<IDirectInput8A *>(this->dinput)->Release();
            this->dinput = NULL;
        }
        g_GameErrorContext.Log("DirectInput SetDataFormat \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
        return -1;
    }
    if (FAILED(this->keyboard->SetCooperativeLevel(g_Supervisor.mainWindow, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY))) {
        if (this->keyboard != NULL) {
            this->keyboard->Release();
            this->keyboard = NULL;
        }
        reinterpret_cast<SpComHolder *>(this)->Release0C();
        g_GameErrorContext.Log("DirectInput SetCooperativeLevel \x82\xaa\x8eg\x97p\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
        return -1;
    }
    this->keyboard->Acquire();
    g_GameErrorContext.Log("DirectInput \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n");
    this->dinput->EnumDevices(DI8DEVCLASS_GAMECTRL, (void *)CsdEnumJoysticksCb, NULL, DIEDFL_ATTACHEDONLY);
    if (this->pad != NULL) {
        this->pad->SetDataFormat(&c_dfDIJoystick2);
        this->pad->SetCooperativeLevel(g_Supervisor.mainWindow, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);
        g_WswDiDevCaps[0] = 0x2c;
        this->pad->GetCapabilities(g_WswDiDevCaps);
        g_CbjJoyIdx = 0;
        reinterpret_cast<IDirectInputDevice8A *>(this->pad)->EnumObjects(
            reinterpret_cast<LPDIENUMDEVICEOBJECTSCALLBACKA>(CbjEnumJoyAxisCb), NULL, 0);
        g_GameErrorContext.Log("\x97L\x8c\xf8\x82\xc8\x83p\x83" "b\x83h\x82\xf0\x94\xad\x8c\xa9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n");
    }
    return 0;
}

namespace {
struct InputPresenceFlags {
    unsigned int otherLow : 10;
    unsigned int keyboard : 1;
    unsigned int joystick : 1;
    unsigned int otherHigh : 20;
};
}

void InitializeAppInput() {
    WswInputSupervisor &input = reinterpret_cast<WswInputSupervisor &>(g_MpwSupervisor);
    g_Supervisor.flags &= ~0xc00u;
    input.InitDirectInput();
    InputPresenceFlags &flags = reinterpret_cast<InputPresenceFlags &>(g_Supervisor.flags);
    flags.keyboard = input.keyboard != NULL;
    flags.joystick = input.pad != NULL;
}

} // namespace th128
