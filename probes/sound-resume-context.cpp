#include "SoundStreamResume.hpp"

extern "C" HRESULT __stdcall SoundResumeViewProbe(th128::SoundResumeView *stream, CWaveFileStream *file,
    BgmTrackInfoStream *info, DWORD seekPosition)
{
    file->ReopenTrack(info, seekPosition);
    return stream->ResumePaused();
}
