#include "TitleChildVm.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;

namespace {
struct TitleLabelsView
{
    unsigned char unknown000[0x28];
    int choice;
    unsigned char unknown02C[0x2CC - 0x2C];
    AnmId options;
    AnmId keys;
};
static_assert(offsetof(TitleLabelsView, options) == 0x2CC, "options root ID");
static_assert(offsetof(TitleLabelsView, keys) == 0x2D0, "keys root ID");

// The expanded paths search both lists anew after each child update.
__forceinline AnmVm *FindLabelRoot(AnmId id)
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

__forceinline void SetLabelChildFrame(AnmId &rootId, int scriptId, short frame)
{
    AnmVm *root = FindLabelRoot(rootId);
    if (root == 0)
        rootId.id = 0;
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
    TitleLabelsView *title = reinterpret_cast<TitleLabelsView *>(owner);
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
        SetLabelChildFrame(title->options, row + 17, active);
        SetLabelChildFrame(title->options, row + 22, active);
    }

    if (title->choice > 0)
    {
        SetLabelChildFrame(title->options, 0x1B, inactive);
        SetLabelChildFrame(title->options, 0x1C, inactive);
        SetLabelChildFrame(title->options, 0x1D, inactive);
        SetLabelChildFrame(title->options, 0x1E, inactive);
        SetLabelChildFrame(title->options, 0x1F, inactive);
        SetLabelChildFrame(title->options, 0x20, inactive);
        SetLabelChildFrame(title->options, 0x21, inactive);
        SetLabelChildFrame(title->options, 0x22, inactive);
    }

    if (title->choice > 1)
    {
        SetLabelChildFrame(title->options, 0x23, inactive);
        SetLabelChildFrame(title->options, 0x24, inactive);
        SetLabelChildFrame(title->options, 0x25, inactive);
        SetLabelChildFrame(title->options, 0x26, inactive);
        SetLabelChildFrame(title->options, 0x27, inactive);
        SetLabelChildFrame(title->options, 0x28, inactive);
        SetLabelChildFrame(title->options, 0x29, inactive);
        SetLabelChildFrame(title->options, 0x2A, inactive);
    }
    else if (title->choice < 1)
    {
        SetLabelChildFrame(title->options, 0x23, active);
        SetLabelChildFrame(title->options, 0x24, active);
        SetLabelChildFrame(title->options, 0x25, active);
        SetLabelChildFrame(title->options, 0x26, active);
        menu->SetChildFrame(1, 0x27, active);
        menu->SetChildFrame(1, 0x28, active);
        menu->SetChildFrame(1, 0x29, active);
        menu->SetChildFrame(1, 0x2A, active);
    }
}

// 0x004497C0: refresh the key-config rows and their two digit pairs.
void __stdcall UpdateTitleKeyLabels(TitleFrameView *owner)
{
    TitleLabelsView *title = reinterpret_cast<TitleLabelsView *>(owner);
    TitleMenuChildVms *menu = reinterpret_cast<TitleMenuChildVms *>(owner);
    const short inactive = 30;
    const short active = 31;
    int row = 0;
    for (; row < title->choice; ++row)
    {
        menu->SetChildFrame(2, row + 0x2B, inactive);
        menu->SetChildFrame(2, row + 0x32, inactive);
        if (row < 5)
        {
            menu->SetChildFrame(2, row * 2 + 0x39, inactive);
            menu->SetChildFrame(2, row * 2 + 0x3A, inactive);
            menu->SetChildFrame(2, row * 2 + 0x43, inactive);
            menu->SetChildFrame(2, row * 2 + 0x44, inactive);
        }
    }
    for (++row; row < 7; ++row)
    {
        SetLabelChildFrame(title->keys, row + 0x2B, active);
        SetLabelChildFrame(title->keys, row + 0x32, active);
    }
    for (int key = title->choice + 1; key < 5; ++key)
    {
        SetLabelChildFrame(title->keys, key * 2 + 0x39, active);
        SetLabelChildFrame(title->keys, key * 2 + 0x3A, active);
        SetLabelChildFrame(title->keys, key * 2 + 0x43, active);
        SetLabelChildFrame(title->keys, key * 2 + 0x44, active);
    }
}
} // namespace th128
