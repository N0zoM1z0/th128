#include "AsciiInfCore.hpp"
#include "AnmViewport.hpp"

// 0x004071C0: SetViewport's 2D twin; selects a viewport slot, applies its
// 2D view and pushes the D3D viewport.
void AsciiSupervisorMini::SetViewport2D(int index)
{
    currentViewport = &viewports[index];
    reinterpret_cast<AnmSpriteViewport *>(currentViewport)->Set2DView();
    device->vtbl->SetViewport(device, currentViewport->d3dViewport);
    currentViewportIndex = index;
}
