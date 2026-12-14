#include "NumericPopupLifecycle.hpp"
#include "AnmSpriteResourceView.hpp"
#include "AsciiStartup.hpp"
#include "Chain.hpp"
#include "ChainCallbackAdapters.hpp"
#include "MediumCleanWave.hpp"
#include "MotionPopupHelpers.hpp"
#include "SoundTestMenu.hpp"
#include "SoundTestPanelCtor.hpp"

#include <stddef.h>
#include <string.h>

namespace th128 {

// The draw and update chains see the same object through their own views.
// Draw visits all thirteen entries; ShowNumericPopup cycles the first ten.
struct NumericPopupPanel
{
    unsigned int flags;
    unsigned int unknown004;
    ChainElem *calc;
    ChainElem *draw;
    AnmResource *resource;
    int nextEntry;
    AnmVm vm;
    NumericPopupEntry entries[13];

    NumericPopupPanel();
    int Register();
};

static_assert(offsetof(NumericPopupPanel, vm) == 0x18, "popup VM offset");
static_assert(offsetof(NumericPopupPanel, entries) == 0x500, "popup entry offset");
static_assert(sizeof(NumericPopupPanel) == 0x840, "popup panel size");

inline NumericPopupPanel::NumericPopupPanel()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_SoundTestPanelState = reinterpret_cast<SoundTestPanelState *>(this);
}

// 0x00443970: attach the two chain elements and bind the first digit sprite.
int NumericPopupPanel::Register()
{
    resource = g_AsciiStartup->resource;

    ChainElem *calcEntry = new ChainElem;
    calcEntry->SetCallback(SoundTestPanelOnTick);
    calcEntry->arg = this;
    calcEntry->flags = (calcEntry->flags & ~2U) | 1U;
    g_Chain->RegisterCalc(calcEntry, 16);
    calc = calcEntry;

    ChainElem *drawEntry = new ChainElem;
    drawEntry->SetCallback(SoundTestPanelDraw);
    drawEntry->arg = this;
    drawEntry->flags = (drawEntry->flags & ~2U) | 1U;
    g_Chain->RegisterDraw(drawEntry, 45);
    draw = drawEntry;

    AnmVm &sprite = vm;
    AnmResource *const source = resource;
    sprite.ResetForReuse();
    sprite.resource = source;
    reinterpret_cast<AnmSpriteResourceView *>(source)->SetSprite(
        reinterpret_cast<Zc8AnmVm *>(&sprite), 196);
    return 0;
}

// 0x00443B40: allocation and failure unwind for the popup panel.
NumericPopupPanel *CreateNumericPopupPanel()
{
    NumericPopupPanel *panel = new NumericPopupPanel;
    if (panel->Register() != 0)
    {
        if (panel != 0)
        {
            reinterpret_cast<McwSoundTest *>(panel)->~McwSoundTest();
            ::operator delete(panel);
        }
        return 0;
    }
    return panel;
}

} // namespace th128
