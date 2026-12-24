#include "AnmManager.hpp"
#include "AnmText.hpp"
#include "AsciiStartup.hpp"
#include "CardActivityViews.hpp"
#include "CardIceHelpers.hpp"
#include "Input.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave14.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"

#include <dinput.h>
#include <string.h>

namespace th128 {
struct TitleFrameView;
void CreateTitleMenuVm(TitleFrameView *owner, int script);
extern AnmResource *g_GuiDialogResource; // 0x004D33F0
extern unsigned char g_TitleCardKeyEdges[256]; // 0x004DB6E0
extern unsigned char g_TitleCardPreviousKeys[256]; // 0x004DBA10
extern unsigned char g_TitleCardKeys[256]; // 0x004DBB10
extern unsigned int g_TitleCardShortcutProgress; // 0x004DB7E0
extern int g_TitleCardShortcutFrames; // 0x004DB7E4
extern const int g_TitleCardShortcut[12] = {
    DIK_Y, DIK_E, DIK_B, DIK_I, DIK_S, DIK_U,
    DIK_T, DIK_H, DIK_E, DIK_H, DIK_O, DIK_P
};

struct TitleCardHistory {
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor category, filter, page;
    int shownCount;
    ZunTimer timer;
    AnmId menuIds[0xD6];
    AnmId header;
    AnmId rows[10];

    int RefreshRows();
};
static_assert(offsetof(TitleCardHistory, category) == 0x28 &&
    offsetof(TitleCardHistory, filter) == 0x100 && offsetof(TitleCardHistory, page) == 0x1D8 &&
    offsetof(TitleCardHistory, timer) == 0x2B4 && offsetof(TitleCardHistory, menuIds) == 0x2C8 &&
    offsetof(TitleCardHistory, rows) == 0x624, "title card history view");

namespace {
__forceinline void SelectCardCursor(MenuCursor &cursor, int index) {
    const int count = cursor.count;
    if (count != 0)
        cursor.value = (index >= count) ? count - 1 : index;
    else
        cursor.value = index;
}

inline int HistoryFilter(const TitleCardHistory &title) {
    return title.category.value == 6 ? 4 : title.filter.value;
}

// The four title-state paths each make their own call to the card counter.
__forceinline void CountHistoryPages(TitleCardHistory &title) {
    title.page.count = (CardCountByteMatches250(HistoryFilter(title)) + 9) / 10 + 1;
}

inline bool CardDirection(unsigned int mask) {
    return (g_Ib1InputStates[0].pressed & mask) || (g_Ib1InputStates[0].repeated & mask);
}

inline void StopCardMenuVm(AnmId &id) {
    g_AnmManager->StopVmById(id, 1);
    id.id = 0;
}

__forceinline void StopCardMenuSlot(TitleCardHistory &title, int slot) {
    g_AnmManager->StopVmById(title.menuIds[slot], 1);
    title.menuIds[slot].id = 0;
}

inline AnmVm *FindCardRow(AnmId id) {
    if (id.id == 0)
        return 0;
    AnmManager *manager = g_AnmManager;
    for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    return 0;
}
}

struct CardHistoryStorageView {
    unsigned char unknown0000[0x37A0];
    CardHistoryRecord records[250];
};

int TitleCardHistory::RefreshRows() {
    int index = 0;
    const int difficulty = HistoryFilter(*this);
    for (int matches = 0; matches < page.value * 10 - 10; ++index) {
        if (g_CardByteTable[index] == difficulty)
            ++matches;
    }
    shownCount = 0;
    int row = 0;
    for (; row < 10; ++row) {
        while (index < 250 && g_CardByteTable[index] != difficulty)
            ++index;
        if (index >= 250)
            break;
        CardHistoryStorageView *const history = static_cast<CardHistoryStorageView *>(g_CardHistoryStorage);
        const CardHistoryRecord &record = history->records[index];
        AnmId &id = rows[row];
        if (history->records[index].counter08C != 0) {
            char name[168];
            const char *const source = reinterpret_cast<const char *>(record.nameArea);
            strcpy(name, source);
            int length = strlen(name);
            if (length < 42) {
                const int pad = 42 - length;
                memset(name + length, ' ', pad);
                length += pad;
            }
            name[length] = '\0';
            const COLORREF color = history->records[index].counter084 ? 0xFFFF80 :
                (history->records[index].counter080 ? 0xFFFFA0 : 0xDFDFDF);
            AnmVm *vm = FindCardRow(id);
            if (!vm)
                id.id = 0;
            reinterpret_cast<AnmTextVmView *>(vm)->DrawTextAtHalfCenter(color, 0, 0, 0,
                "No.%3d %s %3d/%4d/%4d", ++index, name, record.counter084,
                record.counter080, record.counter08C);
        } else {
            AnmVm *vm = g_AnmManager->GetVmById(id);
            if (!vm)
                id.id = 0;
            // Twenty-one CP932 fullwidth question marks in the unseen row.
            reinterpret_cast<AnmTextVmView *>(vm)->DrawTextAtHalfCenter(0x808080, 0, 0, 0,
                "No.%3d " "\201H\201H\201H\201H\201H\201H\201H"
                "\201H\201H\201H\201H\201H\201H\201H"
                "\201H\201H\201H\201H\201H\201H\201H" " %3d/%4d/%4d",
                ++index, history->records[index].counter084, history->records[index].counter080, history->records[index].counter08C);
        }
        ++shownCount;
    }
    for (; row < 10; ++row) {
        AnmId &id = rows[row];
        AnmVm *vm = FindCardRow(id);
        if (!vm)
            id.id = 0;
        reinterpret_cast<AnmTextVmView *>(vm)->DrawTextAtHalfCenter(0xFFFFFFFFu, 0, 0, 0, " ");
    }
    return 0;
}

int __stdcall UpdateTitleMode10(TitleFrameView *owner) {
    TitleCardHistory &title = *reinterpret_cast<TitleCardHistory *>(owner);
    TaTitleMgrExact *manager = reinterpret_cast<TaTitleMgrExact *>(owner);
    Ow14TitleMenu *menu = reinterpret_cast<Ow14TitleMenu *>(owner);
    switch (title.step) {
    case 0: {
        title.category.count = 7;
        SelectCardCursor(title.category, 0);
        title.filter.count = 4;
        SelectCardCursor(title.filter, 1);
        title.filter.wraps = 1;
        CountHistoryPages(title);
        SelectCardCursor(title.page, 0);
        title.page.wraps = 1;
        if (title.header.id == 0) {
            const AnmId created = g_AsciiStartup->resource->CreateVmByScript(0x18, 0, 23, 0);
            title.header.id = created.id;
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x6D, 0, 23, 0);
            title.menuIds[0x6D].id = created.id;
        }
        manager->SetSubStateAndResetTimer(1);
        const int categoryScript = title.category.value + 0x84;
        {
            const AnmId created = title.menuAnm->CreateVmByScript(categoryScript, 0, 23, 0);
            title.menuIds[categoryScript].id = created.id;
        }
        if (title.category.value == 6) {
            const AnmId created = title.menuAnm->CreateVmByScript(0x91, 0, 23, 0);
            title.menuIds[0x91].id = created.id;
        } else {
            CreateTitleMenuVm(owner, title.filter.value + 0x8D);
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x95, 0, 23, 0);
            title.menuIds[0x95].id = created.id;
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x96, 0, 23, 0);
            title.menuIds[0x96].id = created.id;
        }
        {
            AnmId &slot = title.menuIds[0x97];
            const AnmId created = title.menuAnm->CreateVmByScript(0x97, 0, 23, 0);
            slot = created;
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x98, 0, 23, 0);
            title.menuIds[0x98].id = created.id;
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x92, 0, 23, 0);
            title.menuIds[0x92].id = created.id;
        }
        {
            AnmId &slot = title.menuIds[0x93];
            const AnmId created = title.menuAnm->CreateVmByScript(0x93, 0, 23, 0);
            slot = created;
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x94, 0, 23, 0);
            title.menuIds[0x94].id = created.id;
        }
        {
            const AnmId created = title.menuAnm->CreateVmByScript(0x99, 0, 23, 0);
            title.menuIds[0x99].id = created.id;
        }
        // Fall through to the entrance timer.
    }
    case 1:
        if (title.timer.current > 6) {
            manager->SetSubStateAndResetTimer(2);
            break;
        }
        break;
    case 2: {
        MenuCursor &category = title.category;
        category.previous = category.value;
        MenuCursor &page = title.page;
        page.previous = page.value;
        if (category.value != 6) {
            MenuCursor &filter = title.filter;
            filter.previous = filter.value;
            if (CardDirection(0x10)) {
                filter.Move(-1);
                g_AnmManager->SetInterruptAndUpdate(title.menuIds[0x97], 2);
            }
            if (CardDirection(0x20)) {
                filter.Move(1);
                g_AnmManager->SetInterruptAndUpdate(title.menuIds[0x98], 2);
            }
            if (filter.previous != filter.value) {
                g_SoundManager.PlaySfx(10);
                Ow14StopAndClearTitleVm(menu, 0x8D);
                Ow14StopAndClearTitleVm(menu, 0x8E);
                Ow14StopAndClearTitleVm(menu, 0x8F);
                Ow14StopAndClearTitleVm(menu, 0x90);
                Ow14StopAndClearTitleVm(menu, 0x91);
                CreateTitleMenuVm(owner, filter.value + 0x8D);
                if (page.value > 0) {
                    SelectCardCursor(page, 1);
                    title.RefreshRows();
                }
                CountHistoryPages(title);
            }
        }
        if (CardDirection(0x40)) {
            category.Move(-1);
            g_AnmManager->SetInterruptAndUpdate(title.menuIds[0x95], 2);
        }
        if (CardDirection(0x80)) {
            category.Move(1);
            g_AnmManager->SetInterruptAndUpdate(title.menuIds[0x96], 2);
        }
        if (category.previous != category.value) {
            g_SoundManager.PlaySfx(10);
            StopCardMenuSlot(title, title.category.previous + 0x84);
            CreateTitleMenuVm(owner, category.value + 0x84);
            if (category.value == 6) {
                Ow14StopAndClearTitleVm(menu, title.filter.value + 0x8D);
                CreateTitleMenuVm(owner, 0x91);
            } else if (title.category.previous == 6) {
                Ow14StopAndClearTitleVm(menu, 0x91);
                CreateTitleMenuVm(owner, title.filter.value + 0x8D);
            }
            CountHistoryPages(title);
            if (title.page.value > 0)
                title.RefreshRows();
        }
        if (g_Ib1InputStates[0].pressed & 0x80201u) {
            if (page.value == 0) {
                for (int i = 0; i < 10; ++i) {
                    const AnmId created = g_GuiDialogResource->CreateVmByScript(0x19 + i, 0, 23, 0);
                    title.rows[i].id = created.id;
                }
            }
            CountHistoryPages(title);
            page.Move(1);
            if (page.value == 0) {
                for (int i = 0; i != 10; ++i)
                    g_AnmManager->StopVmById(title.rows[i], 1);
            } else {
                title.RefreshRows();
            }
            g_SoundManager.PlaySfx(7);
        }
        if (title.filter.value == 3 && category.value == 5) {
            if (g_Ib1InputStates[0].pressed & 0x80303u) {
                g_TitleCardShortcutProgress = 0;
                g_TitleCardShortcutFrames = 0;
            }
            memcpy(g_TitleCardPreviousKeys, g_TitleCardKeys, sizeof(g_TitleCardKeys));
            const int keyboardMode = PollKeyboardState(g_TitleCardKeys);
            if (keyboardMode == 2) {
                memset(g_TitleCardKeyEdges, 0, sizeof(g_TitleCardKeyEdges));
                g_TitleCardKeyEdges[DIK_A] = g_TitleCardKeys['A'];
                g_TitleCardKeyEdges[DIK_B] = g_TitleCardKeys['B'];
                g_TitleCardKeyEdges[DIK_C] = g_TitleCardKeys['C'];
                g_TitleCardKeyEdges[DIK_D] = g_TitleCardKeys['D'];
                g_TitleCardKeyEdges[DIK_E] = g_TitleCardKeys['E'];
                g_TitleCardKeyEdges[DIK_F] = g_TitleCardKeys['F'];
                g_TitleCardKeyEdges[DIK_G] = g_TitleCardKeys['G'];
                g_TitleCardKeyEdges[DIK_H] = g_TitleCardKeys['H'];
                g_TitleCardKeyEdges[DIK_I] = g_TitleCardKeys['I'];
                g_TitleCardKeyEdges[DIK_J] = g_TitleCardKeys['J'];
                g_TitleCardKeyEdges[DIK_K] = g_TitleCardKeys['K'];
                g_TitleCardKeyEdges[DIK_L] = g_TitleCardKeys['L'];
                g_TitleCardKeyEdges[DIK_M] = g_TitleCardKeys['M'];
                g_TitleCardKeyEdges[DIK_N] = g_TitleCardKeys['N'];
                g_TitleCardKeyEdges[DIK_O] = g_TitleCardKeys['O'];
                g_TitleCardKeyEdges[DIK_P] = g_TitleCardKeys['P'];
                g_TitleCardKeyEdges[DIK_Q] = g_TitleCardKeys['Q'];
                g_TitleCardKeyEdges[DIK_R] = g_TitleCardKeys['R'];
                g_TitleCardKeyEdges[DIK_S] = g_TitleCardKeys['S'];
                g_TitleCardKeyEdges[DIK_T] = g_TitleCardKeys['T'];
                g_TitleCardKeyEdges[DIK_U] = g_TitleCardKeys['U'];
                g_TitleCardKeyEdges[DIK_V] = g_TitleCardKeys['V'];
                g_TitleCardKeyEdges[DIK_W] = g_TitleCardKeys['W'];
                g_TitleCardKeyEdges[DIK_X] = g_TitleCardKeys['X'];
                g_TitleCardKeyEdges[DIK_Y] = g_TitleCardKeys['Y'];
                g_TitleCardKeyEdges[DIK_Z] = g_TitleCardKeys['Z'];
                memcpy(g_TitleCardKeys, g_TitleCardKeyEdges, sizeof(g_TitleCardKeys));
            }
            if (keyboardMode == 1 || keyboardMode == 2) {
                for (int i = 0; i < 256; i += 4) {
                    g_TitleCardKeyEdges[i] = (g_TitleCardPreviousKeys[i] ^ g_TitleCardKeys[i]) & g_TitleCardKeys[i];
                    g_TitleCardKeyEdges[i + 1] = (g_TitleCardPreviousKeys[i + 1] ^ g_TitleCardKeys[i + 1]) & g_TitleCardKeys[i + 1];
                    g_TitleCardKeyEdges[i + 2] = (g_TitleCardPreviousKeys[i + 2] ^ g_TitleCardKeys[i + 2]) & g_TitleCardKeys[i + 2];
                    g_TitleCardKeyEdges[i + 3] = (g_TitleCardPreviousKeys[i + 3] ^ g_TitleCardKeys[i + 3]) & g_TitleCardKeys[i + 3];
                }
                if (g_TitleCardShortcutProgress >= 12) {
                    memset(static_cast<unsigned char *>(g_CardHistoryStorage) + 0x337E, 0x11, 16);
                    g_SoundManager.PlaySfx(18);
                    g_TitleCardShortcutProgress = 0;
                } else if (g_TitleCardKeyEdges[g_TitleCardShortcut[g_TitleCardShortcutProgress]] & 0x80) {
                    ++g_TitleCardShortcutProgress;
                    g_TitleCardShortcutFrames = 0;
                } else {
                    unsigned char pressed = 0;
                    for (int i = 0; i < 0x39; ++i)
                        pressed |= g_TitleCardKeyEdges[i];
                    if (pressed & 0x80)
                        g_TitleCardShortcutProgress = 0;
                }
            }
            if (++g_TitleCardShortcutFrames > 300) {
                g_TitleCardShortcutProgress = 0;
                g_TitleCardShortcutFrames = 0;
            }
        }
        if (g_Ib1InputStates[0].pressed & 0x102u) {
            title.step = 3;
            title.timer.Initialize();
            title.timer.currentF = 0.0f;
            title.timer.current = 0;
            title.timer.previous = -1;
            g_SoundManager.PlaySfx(9);
            g_AnmManager->StopVmById(title.menuIds[0x8D], 1);
            title.menuIds[0x8D].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x8E], 1);
            title.menuIds[0x8E].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x8F], 1);
            title.menuIds[0x8F].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x90], 1);
            title.menuIds[0x90].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x91], 1);
            title.menuIds[0x91].id = 0;
            StopCardMenuSlot(title, category.value + 0x84);
            g_AnmManager->StopVmById(title.menuIds[0x95], 1);
            title.menuIds[0x95].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x96], 1);
            title.menuIds[0x96].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x97], 1);
            title.menuIds[0x97].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x98], 1);
            title.menuIds[0x98].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x92], 1);
            title.menuIds[0x92].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x93], 1);
            title.menuIds[0x93].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x94], 1);
            title.menuIds[0x94].id = 0;
            g_AnmManager->StopVmById(title.menuIds[0x99], 1);
            title.menuIds[0x99].id = 0;
            for (int i = 0; i != 10; ++i)
                g_AnmManager->StopVmById(title.rows[i], 1);
            break;
        }
        break;
    }
    case 3:
        if (title.timer.current >= 6) {
            StopCardMenuVm(title.menuIds[0x6D]);
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(owner), 1);
            title.category.Pop();
        }
        break;
    }
    return 1;
}
}
