#include "SceneFlash.hpp"
#include "CleanWaveA.hpp"
#include "ItemVmReset.hpp"

namespace th128 {
extern SceneFlashOwner *g_CurrentScene;        // 0x004B8928, the scene in play

// 0x00406350: re-enable the scene's chain entries, mark every background
// object live and give each object part a fresh VM bound to its script, then
// rewind the command cursor (+0x4C) to the start of the stage commands.
void ResetSceneBackgroundObjects()
{
    SceneFlashOwner *scene = g_CurrentScene;
    scene->calcElement->flags |= 2;
    scene->drawElement->flags |= 2;
    scene->secondaryElement->flags |= 2;
    int vmIndex = 0;
    for (int i = 0; i < reinterpret_cast<CwaBgHeader *>(scene->stageData)->count; ++i) {
        reinterpret_cast<CwaBgObj *>(scene->stageObjects[i])->flags = 1;
        CwaBgObj *object = reinterpret_cast<CwaBgObj *>(scene->stageObjects[i]);
        for (CwaBgPart *part = &object->firstPart; part->type >= 0;
             part = reinterpret_cast<CwaBgPart *>(reinterpret_cast<char *>(part) + part->size)) {
            FontVmView *vm = reinterpret_cast<FontVmView *>(
                &static_cast<AnmVm *>(scene->backgroundData)[vmIndex]);
            int script = part->pad04;
            AnmResource *resource = scene->stageResource;
            vm->Vm()->ResetForReuse();
            vm->fontWidth = 0x10;
            vm->fontHeight = 0x10;
            resource->BindVmScript(vm->Vm(), script);
            part->vmIndex = (short)vmIndex;
            ++vmIndex;
        }
    }
    *reinterpret_cast<unsigned char **>(scene->unknown04C) = scene->stageCommands;
}
}
