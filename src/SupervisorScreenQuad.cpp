#include "AnmManager.hpp"
#include "Supervisor.hpp"
#include "ZunMath.hpp"
#include <d3d9.h>

#include <string.h>

// 2D vertex array shared by the screen drawing helpers: position, colour, uv.
struct ScreenQuadVertex {
    ZunVec3 position;
    DWORD color;
    float u, v;
};

extern ScreenQuadVertex g_ScreenQuadVertices[4];       // 0x004DAF98

namespace {
struct RendererQuadVertex {
    ZunVec3 position;
    float u, v;
};

// The renderer's unit quad inside the animation manager.
struct RendererQuadState {
    unsigned char unknown000000[0x4E9698];
    IDirect3DVertexBuffer9 *vertexBuffer;              // +4E9698
    RendererQuadVertex quad[4];                        // +4E969C
};

}

// 0x00464320: build the quad every sprite is drawn with and bind it.
void InitializeAnimationRenderer()
{
    RendererQuadState &renderer = *reinterpret_cast<RendererQuadState *>(g_AnmManager);
    renderer.quad[0].position.x = renderer.quad[2].position.x = -128.0f;
    renderer.quad[1].position.x = renderer.quad[3].position.x = 128.0f;
    renderer.quad[2].position.y = renderer.quad[3].position.y = 128.0f;
    renderer.quad[0].position.y = renderer.quad[1].position.y = -128.0f;
    renderer.quad[0].position.z = renderer.quad[1].position.z = renderer.quad[2].position.z = renderer.quad[3].position.z = 0.0f;
    renderer.quad[0].u = renderer.quad[2].u = 0.0f;
    renderer.quad[1].u = renderer.quad[3].u = 1.0f;
    renderer.quad[2].v = renderer.quad[3].v = 1.0f;
    renderer.quad[0].v = renderer.quad[1].v = 0.0f;

    g_ScreenQuadVertices[0].position = renderer.quad[0].position;
    g_ScreenQuadVertices[1].position = renderer.quad[1].position;
    g_ScreenQuadVertices[2].position = renderer.quad[2].position;
    g_ScreenQuadVertices[3].position = renderer.quad[3].position;
    IDirect3DDevice9 *const device = g_Supervisor.d3dDevice;
    g_ScreenQuadVertices[0].u = renderer.quad[0].u;
    g_ScreenQuadVertices[0].v = renderer.quad[0].v;
    g_ScreenQuadVertices[1].u = renderer.quad[1].u;
    g_ScreenQuadVertices[1].v = renderer.quad[1].v;
    g_ScreenQuadVertices[2].u = renderer.quad[2].u;
    g_ScreenQuadVertices[2].v = renderer.quad[2].v;
    g_ScreenQuadVertices[3].u = renderer.quad[3].u;
    g_ScreenQuadVertices[3].v = renderer.quad[3].v;

    device->CreateVertexBuffer(sizeof(renderer.quad), 0, D3DFVF_XYZ | D3DFVF_TEX1,
        D3DPOOL_MANAGED, &renderer.vertexBuffer, 0);
    void *data;
    renderer.vertexBuffer->Lock(0, 0, &data, 0);
    memcpy(data, renderer.quad, sizeof(renderer.quad));
    renderer.vertexBuffer->Unlock();
    g_Supervisor.d3dDevice->SetStreamSource(0, renderer.vertexBuffer, 0, sizeof(RendererQuadVertex));
}
