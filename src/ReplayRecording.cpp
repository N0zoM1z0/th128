#include "ReplayInitBatch.hpp"
#include "AnmManager.hpp"
#include "CleanBatchB.hpp"
#include "GuiDialogHelpers.hpp"
#include "EffectBitmapHelpers.hpp"
#include "PlayerReplayHelpers.hpp"

extern EffInputStateMini g_RecordingInput; // 0x004DAFF8

namespace {
struct RecordingDialog {
    unsigned char unknown000[0x6C];
    AnmId blockingVm;
};

struct RecordingGui {
    unsigned char unknown000[0x5A1C];
    RecordingDialog *dialog;
};

__forceinline PrReplayChunk *CurrentChunk(void *node)
{
    return static_cast<PrReplayChunk *>(static_cast<CbbListNode *>(node)->data);
}
}

int RibReplayMgr::RecordFrame()
{
    if (g_RibPlayerData == NULL)
        return 1;

    EffInputStateMini &input = g_RecordingInput;
    const unsigned short sample = *reinterpret_cast<const unsigned short *>(&input);
    const unsigned int previous = input.curMask;
    input.curMask = sample;
    input.prevMask = previous;
    input.UpdateRepeatMasks();

    RecordingGui *gui = reinterpret_cast<RecordingGui *>(g_GdGuiObj);
    if (gui == NULL)
        return 1;
    RecordingDialog *dialog = gui->dialog;
    if (dialog != NULL) {
        if (g_AnmManager->GetVmById(dialog->blockingVm) != NULL)
            return 1;
        dialog->blockingVm.id = 0;
    }

    if (field3a4 < 0)
        return 1;
    if (field3a4 % 30 == 0) {
        const double fps = g_PrFpsCounter->field34 + 0.5;
        const unsigned char quantized = fps >= 256.0 ? 255 : static_cast<unsigned char>(static_cast<int>(fps));
        CurrentChunk(curBlockNode)->PushFps(quantized);
    }

    if (CurrentChunk(curBlockNode)->PushInput(
            static_cast<unsigned short>(input.curMask),
            static_cast<unsigned short>(input.outTrigger),
            static_cast<unsigned short>(input.outRelease))) {
        CbbReplayMgr *manager = reinterpret_cast<CbbReplayMgr *>(this);
        curBlockNode = manager->AllocStageBlock(curStage);
    }
    ++field3a4;
    return 1;
}
