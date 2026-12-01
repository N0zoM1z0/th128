#include "../src/SceneEffectFactory.hpp"
extern "C" unsigned int __stdcall SceneEffectFactoryProbe(void *context) {
    return th128::g_SceneEffectDefinition.Create(context).id;
}
