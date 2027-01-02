#include "DebugMenuDrawing.hpp"
#include "AsciiAlignedText.hpp"
#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "CleanBatchD.hpp"
namespace th128 {
namespace {
struct DrawEnemyManager : DebugEnemyManager {
    unsigned int unknown0B8, unknown0BC;
    int count;
};
}
int DebugMenuDrawing::Draw()
{
    ZunVec3 position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "SprtView\n");
    switch (state) {
    case 2:
        g_AsciiInf->color.value = 0xFFFF4040u;
        position.x = 32.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "Loading %s", files[file.value]);
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        return 1;
    case 1:
        position.x = 42.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        if (fileCount != 0)
            reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "File %s", files[file.value]);
        else
            reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "File not found.");
        position.y = 26.0f;
        if (g_DebugMenuEnemies != 0)
            reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "Ecl %s", g_DebugMenuEnemies->scripts->subs[subroutine.value].name);
        else
            reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "Ecl %d", subroutine.value);
        position.y = 36.0f;
        reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "Quit");
        position.x = 32.0f;
        position.y = static_cast<float>(column.value * 10.0 + 16.0);
        reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, ">");
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        if (flags7C0 & 2u) {
            position.x = 320.0f;
            position.y = 240.0f;
            position.z = 0.0f;
            vm.secondaryPosition = position;
            goto DrawPreview;
        }
        break;
    case 4:
        position.x = 500.0f;
        position.y = 240.0f;
        position.z = 0.0f;
        reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "Enemy %d", reinterpret_cast<DrawEnemyManager *>(g_DebugMenuEnemies)->count);
        return 1;
    case 3:
        g_AsciiInf->color.value = 0xFFA0A0A0u;
        position.x = 32.0f;
        position.y = 16.0f;
        position.z = 0.0f;
        reinterpret_cast<AsciiAlignedText *>(g_AsciiInf)->CreateAlignedTextF(&position, "Pos %.3d %.3d", static_cast<int>(field7B0), static_cast<int>(field7B4));
        g_AsciiInf->color.value = 0xFFFFFFFFu;
        if (flags7C0 & 2u) {
            position.x = 320.0f;
            position.y = 240.0f;
            position.z = 0.0f;
            vm.secondaryPosition = position;
            goto DrawPreview;
        }
        break;
    }
    return 1;

DrawPreview:
    AnmDrawLeaf::PixelAlignedSprite(&vm, g_AnmManager);
    return 1;
}
}
int __fastcall CbdCb411bc0(void *owner)
{
    return static_cast<th128::DebugMenuDrawing *>(owner)->Draw();
}
