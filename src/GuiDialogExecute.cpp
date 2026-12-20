// 0x004231F0: run timed dialogue records or the active choice menu.
// The physical owner includes the four trailing switch tables.
#include "GuiDialogTick.hpp"
#include "GuiDialogConstruction.hpp"
#include "GuiDialogHelpers.hpp"
#include "GuiScriptEvents.hpp"
#include "GuiStageCleanup.hpp"
#include "AnmHelpers.hpp"
#include "AnmText.hpp"
#include "EnemyFrame.hpp"
#include "ReplayInitBatch.hpp"
#include "LowFpuWaveB.hpp"
#include "GameThreadHelpers.hpp"
#include "EffectBitmapHelpers.hpp"
#include "CardInfActions.hpp"
#include "OpusWave03.hpp"
#include "OpusWave04.hpp"
#include "OpusWave08.hpp"
#include "SoundManager.hpp"
#include "TinyWave01.hpp"
#include "UpdateTimer.hpp"
#include "ZeroCallBatchA.hpp"
#include "ZeroCallMedium.hpp"
#include "ZeroCallMedium8.hpp"
#include <stdlib.h>
#include <string.h>

namespace th128 {
void __stdcall SetVmPositionByHandle(AnmId *handle, const ZunVec3 &position);
extern EffMode558 g_FrameEffectMode;
void BeginDialogueResultScreen();       // 0x00438170; no-argument result provider
extern int g_DialogPlayerPortrait;      // 0x004B6FD4
extern int g_DialogEnemyPortraits[];    // 0x004B6FD8
extern int g_DialogFaceChildren[2];    // 0x004B7028
extern int g_DialogFaceSprites[2];     // 0x004B7040
extern int g_DialogBaseExpressionChildren[][3]; // 0x004B7050
extern int g_DialogBaseExpressions[][3];        // 0x004B7120
extern int g_DialogAltExpressionsA[3];         // 0x004B71EC
extern int g_DialogAltChildrenA[3];            // 0x004B71F8
extern int g_DialogAltExpressionsB[3];         // 0x004B7204
extern int g_DialogAltChildrenB[3];            // 0x004B7210

namespace {
// The byte-sized record stride does not guarantee aligned numeric payloads.
#pragma pack(push, 1)
template <typename T> struct DialogOperand { T value; };

struct DialogInstruction {
    unsigned short time;
    unsigned char opcode;
    unsigned char operandSize;

    int Int(int index = 0) const {
        int value;
        memcpy(&value, Text() + index * sizeof(value), sizeof(value));
        return value;
    }
    template <typename T> T Operand(int index = 0) const {
        return reinterpret_cast<const DialogOperand<T> *>(Text() + index * sizeof(T))->value;
    }
    const char *Text() const { return reinterpret_cast<const char *>(this + 1); }
};
#pragma pack(pop)
typedef char DialogInstructionSize[sizeof(DialogInstruction) == 4 ? 1 : -1];

const unsigned int kAdvanceButtons = 0x80201;

// Take the manager-slot snapshot for the current record.
inline AnmManager *ReadDialogManager() {
    AnmManager *manager;
    memcpy(&manager, &g_AnmManager, sizeof(manager));
    return manager;
}

inline AnmVm *Resolve(AnmManager *manager, AnmId &id) {
    AnmVm *vm = manager->GetVmById(id);
    if (vm == NULL)
        id.id = 0;
    return vm;
}

__forceinline void SetLineHeight(GuiDialogObject &dialog, AnmManager *manager, AnmId &id) {
    AnmVm *vm = Resolve(manager, id);
    const DialogInstruction *record = reinterpret_cast<const DialogInstruction *>(dialog.script);
    vm->alternatePosition.y = static_cast<float>(record->Operand<int>());
}

__forceinline AnmVm *FindChoiceLabel(AnmManager *manager, AnmId &id, int script) {
    AnmVm *vm = Resolve(manager, id);
    for (AnmVmListNode *node = &vm->childNode; node != NULL; node = node->next) {
        if (node->vm->anmScriptIndex == script)
            return node->vm;
    }
    return NULL;
}

inline void ChangeSprite(AnmVm *vm, int index) {
    Zc8AnmSetSprite(reinterpret_cast<Zc8AnmVm *>(vm),
        reinterpret_cast<Zc8AnmLoaded *>(vm->resource), index);
}

inline AnmTextVmView *TextVm(AnmVm *vm) {
    return reinterpret_cast<AnmTextVmView *>(vm);
}

inline const COLORREF *TextPalette(const GuiDialogObject &dialog) {
    return reinterpret_cast<const COLORREF *>(&dialog.field190);
}

inline COLORREF TextColor(GuiDialogObject &dialog) {
    return TextPalette(dialog)[dialog.field18C];
}

inline int TextFont(GuiDialogObject &dialog) { return 4 + ((dialog.flags >> 1) & 1); }
inline int EffectIndex(GuiDialogObject &dialog) { return dialog.field18C + 2 * ((dialog.flags >> 2) & 3); }

inline const ZunVec3 &TextAnchor(GuiDialogObject &dialog) {
    return *reinterpret_cast<const ZunVec3 *>(&dialog.field19C);
}
inline const GuiDialogPosition &PortraitAnchor(GuiDialogObject &dialog) {
    return (&dialog.position158)[dialog.field18C];
}

__forceinline void MoveTextLine(GuiDialogObject &dialog, int line) {
    if (dialog.field18C >= 1) {
        ZunVec3 shifted = TextAnchor(dialog);
        shifted.x = (float)(shifted.x - (dialog.position1A0.z + 30.0));
        SetVmPositionByHandle(&dialog.vmIds[5], shifted);
        SetVmPositionByHandle(&dialog.vmIds[7], shifted);
        SetVmPositionByHandle(&dialog.vmIds[6], shifted);
        SetVmPositionByHandle(&dialog.vmIds[8], shifted);
    } else {
        SetVmPositionByHandle(&dialog.vmIds[line], TextAnchor(dialog));
    }
}

__forceinline void DrawPlainDialogueText(GuiDialogObject &dialog, AnmId &id, int spacing, const char *text) {
    const unsigned int styleFlags = dialog.flags;
    reinterpret_cast<AnmTextVmView *>(AnmHelpers::ResolveVmIdPtr(&id))
        ->DrawTextAt(TextColor(dialog), 0, 4 + ((styleFlags >> 1) & 1u), 0, spacing, text);
}

__forceinline void DrawFormattedDialogue(AnmId *customId, int customX, int customSpacing,
    const char *custom, const COLORREF *colors, int speaker) {
    reinterpret_cast<AnmTextVmView *>(AnmHelpers::ResolveVmIdPtr(customId))
        ->DrawTextAt(colors[speaker], 0, 6, customX, customSpacing, custom);
}

inline void ResetTextSequence(GuiDialogObject &dialog) {
    dialog.field184 = 0;
    dialog.field188 = 0;
}

// This resource is separately observed at enemy manager +0x8C.
inline AnmResource *PortraitResource() {
    const unsigned char *manager = reinterpret_cast<const unsigned char *>(g_EnemyFrameManager);
    return *reinterpret_cast<AnmResource *const *>(manager + 0x8C);
}

__forceinline bool RouteEnding(int stage) {
    return stage == 3 || stage == 5 || stage == 8 || stage == 10 || stage == 13 || stage == 15;
}

__forceinline void AddRouteClear() {
    // The counters are at +0x660 in the file, with a 0x66C-byte route stride.
    unsigned char *const file = reinterpret_cast<unsigned char *>(g_Ow3ScoreFile);
    const int route = g_RibGameState.route;
    const int rank = g_RibGameState.rank;
    const int *const readCounts = reinterpret_cast<const int *>(file + 0x660);
    if (readCounts[route * 0x19B + rank] < 99999)
        ++reinterpret_cast<int *>(file + 0x660)[route * 0x19B + rank];
}

inline void SetShownStage(int stage) {
    g_RibGameState.stageNum = stage;
    g_Ow3GameModeShown = stage;
}

inline void SelectChoice(MenuCursor &menu, int choice) {
    if (menu.count != 0)
        menu.value = choice >= menu.count ? menu.count - 1 : (choice < 0 ? 0 : choice);
    else
        menu.value = choice;
}
}

static __forceinline bool FinishDialogueExtraStage() {
    GuiStageState *gui = g_GuiStageState;
    gui->flags |= 0x10;
    const int bonus = (g_RibGameState.fieldA4 / 100 + 250) * 40000;
    CardInfActions::AddScore(bonus);
    gui->unknown5A38 += bonus;
    if (g_RibReplayMgr->mode == 1)
        return true;
    AddRouteClear();
    gui->flags |= 8;
    gui->field5A3C = 0;
    g_GdCurStageInfo = reinterpret_cast<GdStageInfo40 *>(g_Ow3ExtraStageNames);
    SetShownStage(23);
    return false;
}

static __forceinline bool FinishDialogueRankedStage() {
    GuiStageState *gui = g_GuiStageState;
    gui->flags |= 0x10;
    int bonus = (g_RibGameState.field1c / 100 - (g_RibGameState.field1c / 100) % 10) * 100;
    switch (g_RibGameState.rank) {
    case 0: bonus += (g_RibGameState.fieldA4 / 100) * 5000; break;
    case 1: bonus += (g_RibGameState.fieldA4 / 100) * 10000; break;
    case 2: bonus += (g_RibGameState.fieldA4 / 100) * 20000; break;
    case 3: bonus += (g_RibGameState.fieldA4 / 100) * 40000; break;
    case 4: bonus += (g_RibGameState.fieldA4 / 100) * 40000; break;
    }
    CardInfActions::AddScore(bonus);
    gui->unknown5A38 += bonus;
    if (g_RibReplayMgr->mode == 1)
        return true;
    gui->flags |= 8;
    gui->field5A3C = 0;
    AddRouteClear();
    const int stage = g_RibGameState.route + 17;
    g_GdCurStageInfo = &g_GdStageTable[stage];
    SetShownStage(stage);
    return false;
}

int GuiDialogScriptState::ExecuteScript() {
    GuiDialogObject &dialog = reinterpret_cast<GuiDialogObject &>(*this);
    if (dialog.field17C > 0)
        --dialog.field17C;

    if (Resolve(g_AnmManager, dialog.nameVm) != NULL) {
        switch (dialog.unknown074) {
        case 0:
            if (dialog.unknown070 == 41) {
                reinterpret_cast<LfbPlayTimeObj &>(g_RibGameState).AccumulatePlayTime();
                dialog.unknown074 = 1;
                dialog.cursor.count = 3;
                dialog.cursor.wraps = 0;
                SelectChoice(dialog.cursor, 2);
                switch (g_RibGameState.stageNum) {
                case 1: {
                    AnmManager *manager = g_AnmManager;
                    AnmVm *first = FindChoiceLabel(manager, dialog.nameVm, 0xA7);
                    if (first->resource != NULL)
                        ChangeSprite(first, 0x70);
                    AnmVm *second = FindChoiceLabel(manager, dialog.nameVm, 0xA8);
                    if (second->resource != NULL)
                        ChangeSprite(second, 0x71);
                    break;
                }
                case 6: {
                    AnmManager *manager = g_AnmManager;
                    AnmVm *first = FindChoiceLabel(manager, dialog.nameVm, 0xA7);
                    if (first->resource != NULL)
                        ChangeSprite(first, 0x6F);
                    AnmVm *second = FindChoiceLabel(manager, dialog.nameVm, 0xA8);
                    if (second->resource != NULL)
                        ChangeSprite(second, 0x71);
                    break;
                }
                case 11: {
                    AnmManager *manager = g_AnmManager;
                    AnmVm *first = FindChoiceLabel(manager, dialog.nameVm, 0xA7);
                    if (first->resource != NULL)
                        ChangeSprite(first, 0x6F);
                    AnmVm *second = FindChoiceLabel(manager, dialog.nameVm, 0xA8);
                    if (second->resource != NULL)
                        ChangeSprite(second, 0x70);
                    break;
                }
                }
            }
            break;
        case 1:
        case 2:
            if ((int)dialog.unknown070 >= 8) {
                dialog.cursor.previous = dialog.cursor.value;
                const unsigned char &direction = reinterpret_cast<const unsigned char &>(g_GdInput21C);
                if (direction & 0x10) {
                    SelectChoice(dialog.cursor, 0);
                    dialog.unknown074 = 2;
                }
                if (direction & 0x20) {
                    SelectChoice(dialog.cursor, 1);
                    dialog.unknown074 = 2;
                }
                if (dialog.cursor.previous != dialog.cursor.value) {
                    g_AnmManager->StopVmById(dialog.nameVm, (short)(dialog.cursor.value + 7));
                    dialog.unknown070 = 0;
                    g_SoundManager.PlaySfx(10);
                }
            }
            if (dialog.unknown074 == 2 && (g_GdInput21C & kAdvanceButtons)) {
                g_AnmManager->StopVmById(dialog.nameVm, (short)(dialog.cursor.value + 9));
                dialog.unknown070 = 0;
                dialog.unknown074 = 3;
                g_SoundManager.PlaySfx(7);
            }
            break;
        case 3:
            if ((int)dialog.unknown070 >= 40) {
                g_AnmManager->StopVmById(dialog.nameVm, 1);
                dialog.nameVm.id = 0;
                GtTimestampObj::Save(reinterpret_cast<GtTimestampObj *>(&g_RibGameState));
            }
            break;
        }
        ++dialog.unknown070;
        return 0;
    }

    if ((g_GdInput21C & 0x200) || (g_GdInput21C & 1))
        dialog.flags |= 0x10;
    if ((dialog.flags & 1) && (dialog.flags & 0x10) &&
        (((g_GdInput210 & 0x200) && (unsigned int)g_GdHold18C[9] >= 20) ||
         ((g_GdInput210 & 1) && (unsigned int)g_GdHold18C[0] >= 20)))
        SetUpdateTimerCurrent(&dialog.timer018, reinterpret_cast<const DialogInstruction *>(dialog.script)->time);

    while (dialog.timer018.current >= reinterpret_cast<const DialogInstruction *>(dialog.script)->time) {
        const DialogInstruction &cmd = *reinterpret_cast<const DialogInstruction *>(dialog.script);
        // Keep independent cases in the observed dispatch layout.
        switch (cmd.opcode) {
        case 0x1A:
            dialog.flags |= 2;
            break;
        case 0x0F: {
            AnmVm *vm = Resolve(ReadDialogManager(), dialog.vmIds[5]);
            const char *text = Tw1DecryptString(reinterpret_cast<const DialogInstruction *>(dialog.script)->Text());
            TextVm(vm)->DrawTextAt(TextColor(dialog), 0, TextFont(dialog), 0, 0, text);
            g_AnmManager->StopVmById(dialog.vmIds[5], 2);
            break;
        }
        case 0x10: {
            AnmVm *vm = Resolve(ReadDialogManager(), dialog.vmIds[6]);
            const char *text = Tw1DecryptString(reinterpret_cast<const DialogInstruction *>(dialog.script)->Text());
            TextVm(vm)->DrawTextAt(TextColor(dialog), 0, TextFont(dialog), 0, 0, text);
            g_AnmManager->StopVmById(dialog.vmIds[6], 2);
            break;
        }
        case 0x1C:
            dialog.field19C = cmd.Operand<float>();
            dialog.position1A0.x = cmd.Operand<float>(1);
            break;
        case 0x11: {
            AnmId *customId;
            GuiDialogVmState &effect = reinterpret_cast<GuiDialogVmState &>(dialog);
            if (dialog.field184 == 0) {
                if (dialog.field188 == 0) {
                    const ZunVec3 &anchor = TextAnchor(dialog);
                    const float &extent = dialog.position1A0.z;
                    effect.CreateEffect(anchor.x, anchor.y, extent, EffectIndex(dialog));
                    dialog.position1A0.z = 0.0f;
                    // The target stages the draw arguments before resolving each handle.
                    DrawPlainDialogueText(dialog, dialog.vmIds[5], 0, " ");
                    DrawPlainDialogueText(dialog, dialog.vmIds[6], 0, " ");
                    DrawPlainDialogueText(dialog, dialog.vmIds[7], 1, " ");
                    const COLORREF *const colors = reinterpret_cast<const COLORREF *>(&dialog.field190);
                    unsigned int styleFlags;
                    memcpy(&styleFlags, &dialog.flags, sizeof(styleFlags));
                    const int font = 4 + ((styleFlags >> 1) & 1u);
                    reinterpret_cast<AnmTextVmView *>(AnmHelpers::ResolveVmIdPtr(&dialog.vmIds[8]))
                        ->DrawTextAt(colors[dialog.field18C], 0, font, 0, 1, " ");
                    dialog.field188 = 1;
                    g_AnmManager->StopVmById(dialog.vmIds[5], 3);
                    g_AnmManager->StopVmById(dialog.vmIds[6], 3);
                    g_AnmManager->StopVmById(dialog.vmIds[7], 3);
                    g_AnmManager->StopVmById(dialog.vmIds[8], 3);
                }
                const char *text = Tw1DecryptString(reinterpret_cast<const DialogInstruction *>(dialog.script)->Text());
                if (*text == '|') {
                    const int customX = atoi(text + 1);
                    const char *spacing = strchr(text + 1, ',') + 1;
                    const int customSpacing = atoi(spacing);
                    const char *custom = strchr(spacing, ',') + 1;
                    customId = &dialog.vmIds[7];
                    DrawFormattedDialogue(customId, customX, customSpacing, custom,
                        TextPalette(dialog), dialog.field18C);
                } else {
                    const float width = (float)((strlen(text) * 10) & ~15u) - 16.0f;
                    const float extent = width > dialog.position1A0.z ? width : dialog.position1A0.z;
                    dialog.position1A0.z = extent;
                    effect.SetEffectValue(extent, EffectIndex(dialog));
                    DrawPlainDialogueText(dialog, dialog.vmIds[5], 0, text);
                    MoveTextLine(dialog, 5);
                    g_AnmManager->StopVmById(dialog.vmIds[5], 2);
                    ++dialog.field184;
                    break;
                }
            } else {
                const char *text = Tw1DecryptString(reinterpret_cast<const DialogInstruction *>(dialog.script)->Text());
                if (*text == '|') {
                    const int customX = atoi(text + 1);
                    const char *spacing = strchr(text + 1, ',') + 1;
                    const int customSpacing = atoi(spacing);
                    const char *custom = strchr(spacing, ',') + 1;
                    customId = &dialog.vmIds[8];
                    DrawFormattedDialogue(customId, customX, customSpacing, custom,
                        TextPalette(dialog), dialog.field18C);
                } else {
                    const unsigned int &alignedWidth = (strlen(text) * 10) & ~15u;
                    const float width = (float)alignedWidth - 16.0f;
                    const float extent = width > dialog.position1A0.z ? width : dialog.position1A0.z;
                    dialog.position1A0.z = extent;
                    effect.SetEffectValue(extent, EffectIndex(dialog));
                    DrawPlainDialogueText(dialog, dialog.vmIds[6], 0, text);
                    MoveTextLine(dialog, 6);
                    g_AnmManager->StopVmById(dialog.vmIds[6], 2);
                    ResetTextSequence(dialog);
                    break;
                }
            }
            SetVmPositionByHandle(customId, TextAnchor(dialog));
            g_AnmManager->StopVmById(*customId, 2);
            break;
        }
        case 0x12:
            AnmHelpers::DeleteVmByIdPtr(&dialog.effectVm);
            g_AnmManager->StopVmById(dialog.vmIds[5], 3);
            g_AnmManager->StopVmById(dialog.vmIds[6], 3);
            g_AnmManager->StopVmById(dialog.vmIds[7], 3);
            g_AnmManager->StopVmById(dialog.vmIds[8], 3);
            break;
        case 0x03: {
            const AnmId portrait = g_GuiStageState->resource->CreateVmByScript(54, NULL, 23, 0);
            dialog.vmIds[4] = portrait;
            break;
        }
        case 0x01: {
            const AnmId portrait = g_EnemyFramePlayer->resource->CreateVmByScript(g_DialogPlayerPortrait, NULL, 23, 0);
            dialog.vmIds[0] = portrait;
            break;
        }
        case 0x02:
            switch (cmd.Int()) {
            case 0: {
                const int script = g_DialogEnemyPortraits[g_RibGameState.stageNum];
                const AnmId portrait = PortraitResource()->CreateVmByScript(script, NULL, 23, 0);
                dialog.vmIds[1] = portrait;
                dialog.unknown1AC = 0;
                break;
            }
            case 1: {
                AnmResource *resource = PortraitResource();
                const AnmId portrait = resource->CreateVmByScript(24, NULL, 23, 0);
                dialog.vmIds[1] = portrait;
                dialog.unknown1AC = 0;
                break;
            }
            case 2: {
                const AnmId portrait = PortraitResource()->CreateVmByScript(28, NULL, 23, 0);
                dialog.vmIds[2] = portrait;
                dialog.unknown1AC = 1;
                break;
            }
            case 3: {
                const AnmId portrait = PortraitResource()->CreateVmByScript(32, NULL, 23, 0);
                dialog.vmIds[3] = portrait;
                dialog.unknown1AC = 2;
                break;
            }
            }
            break;
        case 0x19: {
            AnmManager *manager = ReadDialogManager();
            SetLineHeight(dialog, manager, dialog.vmIds[5]);
            SetLineHeight(dialog, manager, dialog.vmIds[6]);
            SetLineHeight(dialog, manager, dialog.vmIds[7]);
            SetLineHeight(dialog, manager, dialog.vmIds[8]);
            break;
        }
        case 0x17:
            g_AnmManager->StopVmById(dialog.vmIds[0], 7);
            break;
        case 0x18:
            g_AnmManager->StopVmById(dialog.vmIds[1], 7);
            g_AnmManager->StopVmById(dialog.vmIds[2], 7);
            g_AnmManager->StopVmById(dialog.vmIds[3], 7);
            break;
        case 0x04:
            g_AnmManager->StopVmById(dialog.vmIds[0], 1);
            dialog.vmIds[0].id = 0;
            break;
        case 0x05:
            g_AnmManager->StopVmById(dialog.vmIds[1], 1);
            dialog.vmIds[1].id = 0;
            g_AnmManager->StopVmById(dialog.vmIds[2], 1);
            dialog.vmIds[2].id = 0;
            g_AnmManager->StopVmById(dialog.vmIds[3], 1);
            dialog.vmIds[3].id = 0;
            g_AnmManager->StopVmById(dialog.vmIds[9], 1);
            break;
        case 0x06:
            g_AnmManager->StopVmById(dialog.vmIds[5], 1);
            g_AnmManager->StopVmById(dialog.vmIds[6], 1);
            g_AnmManager->StopVmById(dialog.vmIds[7], 1);
            g_AnmManager->StopVmById(dialog.vmIds[8], 1);
            AnmHelpers::DeleteVmByIdPtr(&dialog.effectVm);
            break;
        case 0x07: {
            g_AnmManager->StopVmById(dialog.vmIds[1], 3);
            g_AnmManager->StopVmById(dialog.vmIds[2], 3);
            g_AnmManager->StopVmById(dialog.vmIds[3], 3);
            g_AnmManager->StopVmById(dialog.vmIds[0], 2);
            g_AnmManager->StopVmById(dialog.vmIds[4], 2);
            AnmManager *manager = g_AnmManager;
            dialog.field18C = 0;
            Resolve(manager, dialog.vmIds[5])->alternatePosition.y = 0.0f;
            Resolve(manager, dialog.vmIds[6])->alternatePosition.y = 0.0f;
            Resolve(manager, dialog.vmIds[7])->alternatePosition.y = 0.0f;
            AnmVm *lastSpeakerLine = Resolve(manager, dialog.vmIds[8]);
            lastSpeakerLine->alternatePosition.y = 0.0f;
            dialog.flags &= ~2u;
            ResetTextSequence(dialog);
            break;
        }
        case 0x08: {
            g_AnmManager->StopVmById(dialog.vmIds[0], 3);
            g_AnmManager->StopVmById(dialog.vmIds[1], 2);
            g_AnmManager->StopVmById(dialog.vmIds[2], 2);
            g_AnmManager->StopVmById(dialog.vmIds[3], 2);
            g_AnmManager->StopVmById(dialog.vmIds[4], 3);
            AnmManager *manager = g_AnmManager;
            dialog.field18C = 1;
            Resolve(manager, dialog.vmIds[5])->alternatePosition.y = 0.0f;
            Resolve(manager, dialog.vmIds[6])->alternatePosition.y = 0.0f;
            Resolve(manager, dialog.vmIds[7])->alternatePosition.y = 0.0f;
            AnmVm *lastSpeakerLine = Resolve(manager, dialog.vmIds[8]);
            lastSpeakerLine->alternatePosition.y = 0.0f;
            dialog.flags &= ~2u;
            ResetTextSequence(dialog);
            break;
        }
        case 0x09: {
            g_AnmManager->StopVmById(dialog.vmIds[1], 8);
            g_AnmManager->StopVmById(dialog.vmIds[0], 8);
            g_AnmManager->StopVmById(dialog.vmIds[4], 8);
            dialog.field18C = 2;
            SetVmPositionByHandle(&dialog.vmIds[5], dialog.position170);
            SetVmPositionByHandle(&dialog.vmIds[6], PortraitAnchor(dialog));
            AnmVm *firstLine = Resolve(g_AnmManager, dialog.vmIds[5]);
            AnmManager *managerForSecond = g_AnmManager;
            firstLine->alternatePosition.y = 0.0f;
            Resolve(managerForSecond, dialog.vmIds[6])->alternatePosition.y = 0.0f;
            SetVmPositionByHandle(&dialog.vmIds[7], PortraitAnchor(dialog));
            SetVmPositionByHandle(&dialog.vmIds[8], PortraitAnchor(dialog));
            AnmVm *thirdLine = Resolve(g_AnmManager, dialog.vmIds[7]);
            AnmManager *managerForLast = g_AnmManager;
            thirdLine->alternatePosition.y = 0.0f;
            AnmVm *lastSpeakerLine = Resolve(managerForLast, dialog.vmIds[8]);
            lastSpeakerLine->alternatePosition.y = 0.0f;
            dialog.field184 = 0;
            dialog.field188 = 0;
            dialog.flags |= 2;
            break;
        }
        case 0x0A:
            dialog.flags = (dialog.flags & ~1u) | (cmd.Text()[0] & 1u);
            break;
        case 0x0D:
            for (int i = 0; i < 2; ++i) {
                const DialogInstruction &record = *reinterpret_cast<const DialogInstruction *>(dialog.script);
                const int sprite = g_DialogFaceSprites[i] + record.Operand<int>();
                AnmId child;
                AnmId *found = reinterpret_cast<AnmId *>(
                    AnmHelpers::FindChildIdByIdPtr(&child.id, &dialog.vmIds[0], g_DialogFaceChildren[i]));
                AnmVm *vm = g_AnmManager->GetVmById(*found);
                if (vm != NULL)
                    ChangeSprite(vm, sprite);
            }
            break;
        case 0x0E: {
            const int stage = g_RibGameState.stageNum;
            switch (dialog.unknown1AC) {
            case 0: {
                // The two mode-0 tables share a byte cursor within the stage row.
                int byteOffset = stage * sizeof(*g_DialogBaseExpressions);
                int left = 3;
                const unsigned char *expressions = reinterpret_cast<const unsigned char *>(g_DialogBaseExpressions);
                const unsigned char *children = reinterpret_cast<const unsigned char *>(g_DialogBaseExpressionChildren);
                do {
                    const int expression = *reinterpret_cast<const int *>(expressions + byteOffset);
                    // A set sign bit disables this slot, but it still counts toward the three slots.
                    if ((static_cast<unsigned int>(expression) & 0x80000000u) == 0) {
                        const int script = reinterpret_cast<const DialogInstruction *>(dialog.script)->Int() + expression;
                        AnmId child;
                        AnmHelpers::BindVmScriptByIdPtr(reinterpret_cast<AnmId *>(
                            AnmHelpers::FindChildIdByIdPtr(&child.id, &dialog.vmIds[1 + dialog.unknown1AC],
                                *reinterpret_cast<const int *>(children + byteOffset))), script);
                    }
                    byteOffset += sizeof(int);
                } while (--left);
                break;
            }
            case 1: {
                const int *enabled = g_DialogBaseExpressions[stage];
                for (int i = 0; i < 3; ++i, ++enabled) {
                    if (*enabled >= 0) {
                        const int script = g_DialogAltExpressionsA[i] + reinterpret_cast<const DialogInstruction *>(dialog.script)->Operand<int>();
                        const int portrait = dialog.unknown1AC;
                        const int childScript = g_DialogAltChildrenA[i];
                        AnmId child;
                        AnmHelpers::BindVmScriptByIdPtr(reinterpret_cast<AnmId *>(
                            AnmHelpers::FindChildIdByIdPtr(&child.id, &dialog.vmIds[1 + portrait], childScript)), script);
                    }
                }
                break;
            }
            case 2: {
                const int *enabled = g_DialogBaseExpressions[stage];
                for (int i = 0; i < 3; ++i, ++enabled) {
                    if (*enabled >= 0) {
                        const int script = g_DialogAltExpressionsB[i] + reinterpret_cast<const DialogInstruction *>(dialog.script)->Operand<int>();
                        const int portrait = dialog.unknown1AC;
                        const int childScript = g_DialogAltChildrenB[i];
                        AnmId child;
                        AnmHelpers::BindVmScriptByIdPtr(reinterpret_cast<AnmId *>(
                            AnmHelpers::FindChildIdByIdPtr(&child.id, &dialog.vmIds[1 + portrait], childScript)), script);
                    }
                }
                break;
            }
            }
            break;
        }
        case 0x0B:
            if (dialog.timer02C.current <= 0)
                SetUpdateTimerCurrent(&dialog.timer02C, cmd.Operand<int>());
            dialog.timer02C.Add(-1.0f);
            if ((g_GdInput21C & kAdvanceButtons) || dialog.timer02C.current <= 0) {
                g_SoundManager.PlaySfx(0);
                SetUpdateTimerCurrent(&dialog.timer02C, 0);
                ResetTextSequence(dialog);
            } else {
                if (!(dialog.flags & 1) || !(dialog.flags & 0x10) ||
                    ((unsigned int)GdGetHold18C(9) < 20 && (unsigned int)GdGetHold18C(0) < 20))
                    return 0;
                SetUpdateTimerCurrent(&dialog.timer02C, 0);
                ResetTextSequence(dialog);
            }
            break;
        case 0x0C:
            dialog.field17C = 1;
            break;
        case 0x13:
            Ow8BgmPlayHeard(1, *reinterpret_cast<const int *>(g_GdCurStageInfo->data + 0x20));
            g_GuiStageState->rows[0].resource->CreateVmByScript(4, NULL, 23, 0);
            break;
        case 0x14: {
            struct DialogueVmCreation {
                const ZunVec3 *position;
                int state;
                unsigned int flags;
            };
            const DialogueVmCreation spawn = {NULL, 23, 0};
            int scripts[17] = {0, 10, 10, 33, 10, 33, 10, 10, 33, 10, 33, 10, 10, 33, 10, 33, 16};
            if (dialog.unknown1AC == 0) {
                const AnmId portrait = PortraitResource()->CreateVmByScript(
                    scripts[g_RibGameState.stageNum], spawn.position, spawn.state, spawn.flags);
                dialog.vmIds[9] = portrait;
            } else {
                const AnmId portrait = PortraitResource()->CreateVmByScript(
                    dialog.unknown1AC + 33, spawn.position, spawn.state, spawn.flags);
                dialog.vmIds[9] = portrait;
            }
            break;
        }
        case 0x15: {
            AwardGuiStageBonus();
            ZcPlayerStopAllOptionAnms();
            if (g_RibGameState.flags & 0x10) {
                BeginDialogueResultScreen();
                break;
            }
            if (g_GtGameThread->isReplay != 0 &&
                (reinterpret_cast<const unsigned char *>(g_RibReplayMgr->dataHeader)[10] & 1)) {
                Ow4EndReplayPlayback();
                break;
            }
            if (!RouteEnding(g_RibGameState.stageNum)) {
                if (g_RibGameState.stageNum == 16) {
                    if (FinishDialogueExtraStage()) {
                        Ow4EndReplayPlayback();
                        break;
                    }
                } else {
                    g_FrameEffectMode.SetMode558(12);
                    int branch;
                    memcpy(&branch, &dialog.cursor.value, sizeof(branch));
                    ZcaAdvanceStage(branch);
                }
                break;
            }
            {
                if (FinishDialogueRankedStage()) {
                    Ow4EndReplayPlayback();
                    break;
                }
                break;
            }
        }
        case 0x16:
            if (!RouteEnding(g_RibGameState.stageNum))
                Ow8BgmFadeOut(8.0f);
            else
                Ow8BgmFadeOut(2.0f);
            break;
        case 0x1B:
            Ow8BgmFadeOut(cmd.Operand<float>());
            break;
        case 0x1D:
            dialog.flags = (dialog.flags & ~0xCu) | ((static_cast<unsigned int>(cmd.Int()) << 2) & 0xCu);
            break;
        case 0x1E:
            if (g_GtGameThread->isReplay == 0) {
                const AnmId name = g_GuiStageState->resource->CreateVmByScript(0xA9, NULL, 23, 0);
                dialog.nameVm = name;
                dialog.unknown070 = 0;
                SelectChoice(dialog.cursor, 0);
                dialog.unknown074 = 0;
            }
            break;
        case 0x00:
            if (g_GuiDialogProgress != 0)
                g_GuiDialogProgressCounter = 0;
            g_GuiDialogProgress = 0;
            return -1;
        }
        const DialogInstruction *record = reinterpret_cast<const DialogInstruction *>(dialog.script);
        const unsigned char *const following = dialog.script + sizeof(*record) + record->operandSize;
        dialog.script = following;
    }

    ZunTimer &clock = dialog.timer018;
    clock.previous = clock.current;
    if (*clock.gameSpeed > (double)0.99f && *clock.gameSpeed < 1.01f) {
        ++clock.current;
        clock.currentF = (float)(clock.currentF + 1.0);
    } else {
        float current = *clock.gameSpeed + clock.currentF;
        clock.currentF = current;
        clock.current = (int)current;
    }
    return 0;
}
} // namespace th128
