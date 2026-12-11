#pragma once

#include <d3d9.h>

namespace th128 {

// Desktop display mode sampled before creating a device, used again on
// entry to windowed mode in WinMain.
extern D3DDISPLAYMODE g_AppDesktopMode; // 0x004D3004

int InitializeAppDevice();             // 0x00455560
void InitializeAppViewport();          // 0x00456760

} // namespace th128
