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

GdiFont::GdiFont()
{
    handle = NULL;
    width = 0;
    weight = FW_SEMIBOLD;
    height = 16;
    face = "\x82\x6C\x82\x72 \x83\x53\x83\x56\x83\x62\x83\x4E";
}

void GdiFont::SetFace(const char *name)
{
    face = name;
}

GdiFont::~GdiFont()
{
    if (handle != NULL)
    {
        DeleteObject(handle);
        handle = NULL;
    }
}
