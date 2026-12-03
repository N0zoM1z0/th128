#include "../src/EnemyExtension.hpp"

extern "C" int __stdcall EnemyExtensionProbe(th128::EnemyExtensionActor *actor)
{
    return actor->th128::EnemyExtensionActor::OnSubHook();
}
