#include "../src/SoundMgrWave.hpp"

extern "C" int __stdcall BgmTrackLookupProbe(th128::SmwSoundMgr *a, th128::SmwSoundMgr *b, const char *pathA, const char *pathB) {
    return a->FindTrackIndex(pathA) + b->FindTrackIndex(pathB);
}
