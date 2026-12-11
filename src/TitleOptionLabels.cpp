#include "TitleChildVm.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;

namespace {
struct OptionLabelsView
{
    unsigned char unknown000[0x28];
    int choice;
    unsigned char unknown02C[0x2CC - 0x2C];
    AnmId options;
};
static_assert(offsetof(OptionLabelsView, options) == 0x2CC, "options root ID");

// The expanded paths search both lists anew after each child update.
__forceinline AnmVm *FindOptionsRoot(AnmId id)
{
    if (id.id == 0)
        return 0;
    AnmManager *manager = g_AnmManager;
    for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next)
    {
        if (node->vm->id == id.id)
            return node->vm;
    }
    for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next)
    {
        if (node->vm->id == id.id)
            return node->vm;
    }
    return 0;
}

__forceinline void SetOptionChildFrame(OptionLabelsView *title, int scriptId, short frame)
{
    AnmVm *root = FindOptionsRoot(title->options);
    if (root == 0)
        title->options.id = 0;
    AnmVm *child = Ow6FindChild(root, scriptId);
    if (child->stopCallback != 0)
        child->stopCallback(child, frame);
    child->currentFrame = frame;
    child->Update();
}
}

// 0x00446CB0: refresh the option highlight and the two rows of volume digits.
void __stdcall UpdateTitleOptionLabels(TitleFrameView *owner)
{
    OptionLabelsView *title = reinterpret_cast<OptionLabelsView *>(owner);
    TitleMenuChildVms *menu = reinterpret_cast<TitleMenuChildVms *>(owner);
    const short inactive = 30;
    const short active = 31;
    int row = 0;
    for (; row < title->choice; ++row)
    {
        menu->SetChildFrame(1, row + 17, inactive);
        menu->SetChildFrame(1, row + 22, inactive);
    }
    for (++row; row < 5; ++row)
    {
        SetOptionChildFrame(title, row + 17, active);
        SetOptionChildFrame(title, row + 22, active);
    }

    if (title->choice > 0)
    {
        SetOptionChildFrame(title, 0x1B, inactive);
        SetOptionChildFrame(title, 0x1C, inactive);
        SetOptionChildFrame(title, 0x1D, inactive);
        SetOptionChildFrame(title, 0x1E, inactive);
        SetOptionChildFrame(title, 0x1F, inactive);
        SetOptionChildFrame(title, 0x20, inactive);
        SetOptionChildFrame(title, 0x21, inactive);
        SetOptionChildFrame(title, 0x22, inactive);
    }

    if (title->choice >= 2)
    {
        SetOptionChildFrame(title, 0x23, inactive);
        SetOptionChildFrame(title, 0x24, inactive);
        SetOptionChildFrame(title, 0x25, inactive);
        SetOptionChildFrame(title, 0x26, inactive);
        SetOptionChildFrame(title, 0x27, inactive);
        SetOptionChildFrame(title, 0x28, inactive);
        SetOptionChildFrame(title, 0x29, inactive);
        SetOptionChildFrame(title, 0x2A, inactive);
    }
    else if (title->choice <= 0)
    {
        SetOptionChildFrame(title, 0x23, active);
        SetOptionChildFrame(title, 0x24, active);
        SetOptionChildFrame(title, 0x25, active);
        SetOptionChildFrame(title, 0x26, active);
        menu->SetChildFrame(1, 0x27, active);
        menu->SetChildFrame(1, 0x28, active);
        menu->SetChildFrame(1, 0x29, active);
        menu->SetChildFrame(1, 0x2A, active);
    }
}
} // namespace th128
