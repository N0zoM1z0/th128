#pragma once
#include "SceneMeshConstruction.hpp"
#include "AnmResource.hpp"
namespace th128 {
// TH128 physical views; original class and translation-unit identity unproved.
struct SceneEffectLink {
    void *value;
    SceneEffectLink *next, *previous;
    void Append(SceneEffectLink *node) {
        SceneEffectLink *tail = this;
        while (tail->next != NULL) tail = tail->next;
        if (tail->next != NULL) {
            node->next = tail->next;
            tail->next->previous = node;
        }
        tail->next = node;
        node->previous = tail;
    }
};
struct SceneEffectMeshNode : SceneEffectLink {
    int unknown0C, unknown10;
    SceneScriptMesh *mesh;
    int (__fastcall *update)(AnmVm *);
    void (__fastcall *draw)(AnmVm *);
};
struct SceneEffectDefinition {
    short scriptIndex;
    short unknown02;
    int (__fastcall *initialize)(AnmVm *, void *);
    int (__fastcall *update)(AnmVm *);
    void (__fastcall *draw)(AnmVm *);
    void (__fastcall *destroy)(AnmVm *);
    void (__fastcall *stop)(AnmVm *, int);
    AnmId Create(void *context) const;
};
struct SceneEffectOwner {
    unsigned int flags;
    int unknown04;
    void *calcEntry, *drawEntry;
    AnmResource *resource;
    int unknown14;
    SceneEffectLink meshes;
};
int __fastcall SceneEffectEmissionCallback(AnmVm *vm);
int __fastcall SceneEffectEmissionDrawCallback(AnmVm *vm);
extern SceneEffectOwner *g_SceneEffectOwner;
extern SceneEffectDefinition g_SceneEffectDefinition;
typedef char EffectOwnerResourceOffset[(offsetof(SceneEffectOwner, resource) == 0x10) ? 1 : -1];
typedef char EffectOwnerMeshesOffset[(offsetof(SceneEffectOwner, meshes) == 0x18) ? 1 : -1];
typedef char EffectDefinitionInitOffset[(offsetof(SceneEffectDefinition, initialize) == 4) ? 1 : -1];
typedef char EffectOwnerSize[(sizeof(SceneEffectOwner) == 0x24) ? 1 : -1];
typedef char EffectNodeSize[(sizeof(SceneEffectMeshNode) == 0x20) ? 1 : -1];
typedef char EffectDefinitionSize[(sizeof(SceneEffectDefinition) == 0x18) ? 1 : -1];
}
