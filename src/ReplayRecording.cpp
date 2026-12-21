#include "ReplayInitBatch.hpp"
#include "AnmManager.hpp"
#include "CleanBatchB.hpp"
#include "GuiDialogHelpers.hpp"
#include "OpusWave04.hpp"
#include "PlayerReplayHelpers.hpp"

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

    th128::Ow4InputState &input = th128::g_Ow4Input;
    const unsigned short sample = *reinterpret_cast<const unsigned short *>(&input);
    const int previous = input.buttons;
    input.buttons = sample;
    input.prevButtons = previous;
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
            static_cast<unsigned short>(input.buttons),
            static_cast<unsigned short>(input.analogX),
            static_cast<unsigned short>(input.analogY))) {
        CbbReplayMgr *manager = reinterpret_cast<CbbReplayMgr *>(this);
        curBlockNode = manager->AllocStageBlock(curStage);
    }
    ++field3a4;
    return 1;
}
