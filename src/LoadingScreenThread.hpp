#pragma once

#include "ThreadInf.hpp"

namespace th128 {
// Loader thread view rooted eight bytes after the global Supervisor base.
struct LoadingScreenThreadView {
    unsigned char unknown000[0x7F0];
    ThreadInf loader;

    void StopLoader();
};
}
