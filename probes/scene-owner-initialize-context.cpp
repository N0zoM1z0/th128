#include "../src/SceneFlash.hpp"
extern "C" int __stdcall SceneOwnerInitializeProbe(th128::SceneFlashOwner *scene, const char *path) {
    return scene->Initialize(path);
}
