#include "SceneEffectFactory.hpp"
#include "ZunTimer.hpp"
#include "AnmDraw.hpp"
#include "AnmWave3.hpp"
namespace th128 {
AnmId SceneEffectDefinition::Create(void *context) const {
    SceneEffectOwner *owner = g_SceneEffectOwner;
    AnmId result = { 0 };
    if (scriptIndex >= 0) {
        AnmId created = owner->resource->CreateVmByScript(scriptIndex, NULL, 23, 0);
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

namespace th128 {
struct SceneEffectEmissionData {
    ZunVec3 position;
    ZunTimer timer;
    float scale;
    unsigned int color;
    unsigned int color2;
};
typedef char EmissionTimerOffset[(offsetof(SceneEffectEmissionData, timer) == 0xC) ? 1 : -1];
typedef char EmissionValueOffset[(offsetof(SceneEffectEmissionData, scale) == 0x20) ? 1 : -1];
typedef char EmissionColorOffset[(offsetof(SceneEffectEmissionData, color2) == 0x28) ? 1 : -1];
typedef char EmissionDataSize[(sizeof(SceneEffectEmissionData) == 0x2C) ? 1 : -1];

int __fastcall SceneEffectEmissionCallback(AnmVm *vm) {
    SceneEffectEmissionData *data = static_cast<SceneEffectEmissionData *>(vm->extraData);
    if (data->timer.current < 50) {
        if (data->timer.current != data->timer.previous) {
            g_SceneEffectDefinition.Create(data);
            g_SceneEffectDefinition.Create(data);
        }
        data->scale = (float)(data->scale - 1.5);
        reinterpret_cast<unsigned char *>(&data->color2)[3] += 3;
        data->timer.Increment();
        return 0;
    }
    return 1;
}
}

namespace th128 {
int __fastcall SceneEffectEmissionDrawCallback(AnmVm *vm) {
    SceneEffectEmissionData *data = static_cast<SceneEffectEmissionData *>(vm->extraData);
    AnmDrawLeaf::ApplyState(vm, g_AnmManager);
    reinterpret_cast<Aw3AnmManager *>(g_AnmManager)->DrawFilledCircle(
        data->position.x, data->position.y, data->scale, 0.0f, 32, data->color, data->color2);
    return 0;
}
}
