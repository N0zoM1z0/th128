#pragma once
#include <windows.h>
#include <string>
#include <stddef.h>
struct GdiFont
{
    HFONT handle;
    int width;
    int height;
    std::string face;
    int weight;
    GdiFont();
    ~GdiFont();
    void SetFace(const char *name);
    void Recreate();
};

static_assert(sizeof(std::string) == 0x1c, "VC10 release string extent");
static_assert(offsetof(GdiFont, face) == 0x0c, "font face offset");
static_assert(offsetof(GdiFont, weight) == 0x28, "font weight offset");
