#include "AlignedTextDraw.hpp"

namespace th128 {
int AlignedSoundTest::Draw() {
    ZunVec3 position = { 0.0f, 0.0f, 0.0f };
    ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Sound Test\n");
    switch (state) {
    case 1:
        position.x = 42.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "S.E. %d", soundIndex);
        position.y = 26.0f;
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Quit");
        position.x = 32.0f;
        position.y = (float)(cursor * 10.0 + 16.0);
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, ">");
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        break;
    }
    return 1;
}

int AlignedScriptTest::Draw() {
    ZunVec3 position = { 0.0f, 0.0f, 0.0f };
    ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Spt Test\n");
    switch (state) {
    case 1:
        position.x = 42.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        if (hasFiles != 0)
            ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "File %s", files[fileIndex]);
        else
            ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "File not found.");
        position.y = 26.0f;
        if (ecl != 0)
            ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Ecl %s", ecl->entries[subIndex].name);
        else
            ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Ecl not load");
        position.y = 36.0f;
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Quit");
        position.x = 32.0f;
        position.y = (float)(cursor * 10.0 + 16.0);
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, ">");
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        break;
    case 2:
        g_AsciiInf->color.value = 0xFFFF4040u;
        position.x = 32.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Loading %s", files[fileIndex]);
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        return 1;
    case 3:
        g_AsciiInf->color.value = 0xFFA0A0A0u;
        position.x = 32.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "Pos %.3d %.3d", (int)positionX, (int)positionY);
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        break;
    }
    return 1;
}
}

int __stdcall GmFpsCounterDraw(GmFpsCounter *counter) {
    using namespace th128;
    if (g_AlignedFpsMode == 15 || g_AlignedFpsMode == 4)
        return 1;
    float fps = *(float *)((unsigned char *)counter + 0x34);
    if (g_AsciiInf != 0) {
        unsigned int color;
        if (fps < 30.0)
            color = 0xFF5050FFu;
        else if (fps < 40.0f)
            color = 0xFFA0A0FFu;
        else
            color = 0xFFFFFFFFu;
        ZunVec3 position = { 588.0f, 470.0f, 0.0f };
        g_AsciiInf->color.value = color;
        ((AsciiAlignedText *)g_AsciiInf)->CreateAlignedTextF(&position, "%2.1ffps", (double)fps + 0.05);
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        return 1;
    }
    return 1;
}

namespace th128 {
int __fastcall AlignedScriptTest::DrawHook(void *owner) {
    return ((AlignedScriptTest *)owner)->Draw();
}
int __fastcall AlignedSoundTest::DrawHook(void *owner) {
    return ((AlignedSoundTest *)owner)->Draw();
}
}
