#include "GdiFont.hpp"
void GdiFont::Recreate()
{
    if (handle != NULL)
    {
        DeleteObject(handle);
        handle = NULL;
    }
    handle = CreateFontA(height, width, 0, 0, weight,
        0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_MODERN,
        face.c_str());
}
