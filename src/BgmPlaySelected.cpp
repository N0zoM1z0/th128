#include "BgmPlaySelected.hpp"

namespace th128 {


int BgmPlaySelectedView::PlaySelected(int track)
{
    if (stream == NULL)
        return -1;
    HRESULT result = stream->Play();
    if (FAILED(result))
        return -1;
    currentTrack = track;
    return 0;
}
}
