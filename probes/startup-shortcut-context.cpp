#include "../src/StartupShortcut.hpp"
extern "C" int __stdcall StartupShortcutProbe() {
    int result = th128::CheckStartupShortcut();
    return result + th128::CheckStartupShortcut();
}
