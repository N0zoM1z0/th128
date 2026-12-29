#include "../src/SoundMgrWave.hpp"
#include "../src/SupervisorPauseHelpers.hpp"

namespace th128 {

SmwSoundMgr g_SmwSoundMgr;
SmwSfxTableEntry g_SmwSfxTable[0x4c];
const char *g_SmwWavNames[65];
SmwErrorContext g_SmwErrorCtx;
int g_SmwAudioMode = 0;
const GUID g_SmwGuidNull = { 0, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0 } };
HRESULT (__stdcall *g_SmwDirectSoundCreate8)(const GUID *, ISmwDirectSound8 **, void *) = NULL;
static volatile int g_Sink = 0;

__declspec(noinline) void __cdecl SmwErrorContext::Log(const char *fmt, ...) {
    DWORD t = GetTickCount();
    g_Sink += (int)this + (int)fmt + (int)t;
}

__declspec(noinline) HRESULT SmwCSoundManager::SetPrimaryBufferFormat() {
    DWORD t = GetTickCount();
    g_Sink += (int)this + (int)t;
    return (HRESULT)g_Sink;
}

__declspec(noinline) int SmwSoundMgr::LoadWav(int slotIdx, const char *wavName) {
    DWORD t = GetTickCount();
    g_Sink += (int)this + slotIdx + (int)wavName + (int)t;
    return g_Sink;
}

} // namespace th128

extern "C" int __stdcall SoundMgrWaveProbe(int selector, int arg) {
    using namespace th128;
    if (selector == 1) return ((SmwSoundMgr *)arg)->Initialize((HWND)arg);
    if (selector == 2) return g_SmwSoundMgr.Shutdown();
    if (selector == 3) return ((SmwSoundMgr *)arg)->FindTrackIndex((const char *)arg);
    if (selector == 4) return ((SmwSoundMgr *)arg)->StartStreamingBgm("thbgm.dat");
    if (selector == 5) return g_SmwSoundMgr.PreloadBgm(arg & 15, (const char *)arg);
    if (selector == 6) return g_SmwSoundMgr.LoadPreloadedBgm(arg & 15);
    if (selector == 7) { ((SpSupervisor *)arg)->UnlockCritSec(arg); return g_Sink; }
    return 0;
}
