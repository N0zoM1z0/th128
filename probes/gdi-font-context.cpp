#include "../src/GdiFont.hpp"
#include <new>
extern "C" int __stdcall GdiFontProbe(GdiFont *font, const char *name, int operation)
{
    if (operation == 0) return (int)new (font) GdiFont();
    if (operation == 1) { font->SetFace(name); return (int)font->face.size(); }
    if (operation == 2) { font->~GdiFont(); return 0; }
    font->Recreate();
    return (int)font->handle;
}
