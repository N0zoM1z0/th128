#include "SceneEffectFactory.hpp"
namespace th128 {
AnmId SceneEffectDefinition::Create(void *context) const {
    SceneEffectOwner *owner = g_SceneEffectOwner;
    AnmId result = { 0 };
    if (scriptIndex >= 0) {
        AnmId created = owner->resource->CreateVm(NULL, scriptIndex, 23, 0);
        result = created;
        AnmVm *vm = g_AnmManager->GetVmById(result);
        if (vm == NULL) result.id = 0;
        if (initialize != NULL)
            initialize(vm, context);
        vm->extraDataUpdateCallback = update;
        vm->extraDataDrawCallback = draw;
        vm->onDestroyCallback = destroy;
        vm->stopCallback = stop;
    } else if (scriptIndex == -1) {
        SceneEffectMeshNode *node = new SceneEffectMeshNode();
        owner->meshes.Append(node);
        node->mesh = new SceneScriptMesh(16, 16);
        node->update = update;
        node->draw = draw;
    }
    return result;
}
}
