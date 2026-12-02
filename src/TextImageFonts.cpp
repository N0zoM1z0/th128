#include "TextImageHelpers.hpp"
#include "GdiFont.hpp"
bool TextImage::DrawOutlinedTextWithHeight(int x, int y, const char *text, int height, COLORREF foreground, COLORREF outline)
{
    GdiFont font;
    font.width = 0;
    font.height = height;
    font.Recreate();
    return DrawOutlinedText(font.handle, text, x, y, foreground, outline);
}
