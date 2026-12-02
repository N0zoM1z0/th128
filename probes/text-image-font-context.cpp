#include "../src/GdiFont.hpp"
#include "../src/TextImageHelpers.hpp"
#include <new>
extern "C" int __stdcall TextImageFontProbe(GdiFont *font, const char *name, int operation,
    TextImage *image, int x, int y, int height, COLORREF foreground, COLORREF outline)
{
    if (operation == 0) return (int)new (font) GdiFont();
    if (operation == 1) { font->SetFace(name); return (int)font->face.size(); }
    if (operation == 2) { font->~GdiFont(); return 0; }
    if (operation == 3) return image->DrawOutlinedTextWithHeight(x, y, name, height, foreground, outline);
    font->Recreate();
    return (int)font->handle;
}
