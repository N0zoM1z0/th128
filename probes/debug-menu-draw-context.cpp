#include "DebugMenuDrawing.hpp"
#include "AsciiAlignedText.hpp"
#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "CleanBatchD.hpp"
extern "C" unsigned int __stdcall AsciiAlignedTextProbe(AsciiAlignedText *, AsciiAlignedText *, const ZunVec3 *, const char *, int);
extern "C" int __stdcall DebugMenuDrawProbe(th128::DebugMenuDrawing *menu,
    AsciiAlignedText *ascii, AsciiAlignedText *other, const ZunVec3 *position,
    const char *text, int value, AnmVm *vm, AnmManager *manager)
{
    unsigned int result = AsciiAlignedTextProbe(ascii, other, position, text, value);
    result += AnmDrawLeaf::PixelAlignedSprite(vm, manager);
    CbdReg411040(reinterpret_cast<CbdChainOwner *>(menu));
    return menu->Draw() + result;
}
