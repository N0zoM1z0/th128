#include "../src/GdiFont.hpp"
extern "C" void __stdcall GdiFontProbe(GdiFont *font)
{
    font->Recreate();
}
