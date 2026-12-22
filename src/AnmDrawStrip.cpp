#include "AnmDrawStrip.hpp"

#include "AnmManager.hpp"
#include "Supervisor.hpp"

#include <d3d9.h>

namespace th128 {
namespace {
struct StripVertex {
    float x, y, z, reciprocalW;
    unsigned int color;
};

struct StripManagerState {
    unsigned char unknown000000[0x4E968E];
    unsigned char vertexFormatMode;             // +0x4E968E
};

__forceinline void SubmitStrip(AnmManager *manager)
{
    if (g_AnmManager->spriteStageMode != 0) {
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        g_AnmManager->spriteStageMode = 0;
    }
    StripManagerState *const state = reinterpret_cast<StripManagerState *>(manager);
    if (state->vertexFormatMode != 1) {
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        state->vertexFormatMode = 1;
    }
    g_Supervisor.d3dDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    g_Supervisor.d3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2,
        manager->primitiveVertexCursor, sizeof(StripVertex));
    manager->primitiveVertexCursor += 4 * sizeof(StripVertex) / sizeof(float);
    ++manager->drawCallCount;
}
}

// 0x00462300
int __stdcall AnmDrawStrip::CentredRectangle(AnmManager *manager, float x, float y, float z,
    float width, float height, float angle, unsigned int color)
{
    StripVertex *const vertices =
        reinterpret_cast<StripVertex *>(manager->primitiveVertexCursor);
    float cosine;
    float sine;
    if (angle != 0.0f) {
        const float turn = angle;
        __asm {
            fld turn
            fsincos
            fstp cosine
            fstp sine
        }
    } else {
        sine = 0.0f;
        cosine = 1.0f;
    }
    width = (float)(width * 0.5);
    height = (float)(height * 0.5);
    vertices[0].x = (width * cosine - height * sine) + x;
    vertices[0].y = (width * sine + height * cosine) + y;
    vertices[0].z = z;
    vertices[1].x = x - (width * cosine + height * sine);
    vertices[1].y = (height * cosine - width * sine) + y;
    vertices[1].z = z;
    vertices[2].x = (width * cosine + height * sine) + x;
    vertices[2].y = (width * sine - height * cosine) + y;
    vertices[2].z = z;
    vertices[3].x = (height * sine - width * cosine) + x;
    vertices[3].y = y - (width * sine + height * cosine);
    vertices[3].z = z;
    vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = color;
    vertices[0].reciprocalW = vertices[1].reciprocalW =
        vertices[2].reciprocalW = vertices[3].reciprocalW = 1.0f;
    SubmitStrip(manager);
    return 0;
}

// 0x00462500
int __stdcall AnmDrawStrip::CornerRectangle(float x, float y, float z, float length,
    float width, float angle, unsigned int color)
{
    AnmManager *const manager = g_AnmManager;
    StripVertex *const vertices =
        reinterpret_cast<StripVertex *>(manager->primitiveVertexCursor);
    float cosine;
    float sine;
    if (angle != 0.0f) {
        const float turn = angle;
        __asm {
            fld turn
            fsincos
            fstp cosine
            fstp sine
        }
    } else {
        sine = 0.0f;
        cosine = 1.0f;
    }
    vertices[0].x = x;
    vertices[0].y = y;
    vertices[0].z = z;
    vertices[1].x = cosine * length + x;
    vertices[1].y = sine * length + y;
    vertices[1].z = z;
    vertices[2].x = x - sine * width;
    vertices[2].y = cosine * width + y;
    vertices[2].z = z;
    vertices[3].x = cosine * length - sine * width + x;
    vertices[3].y = sine * length + cosine * width + y;
    vertices[3].z = z;
    vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = color;
    vertices[0].reciprocalW = vertices[1].reciprocalW =
        vertices[2].reciprocalW = vertices[3].reciprocalW = 1.0f;
    SubmitStrip(manager);
    return 0;
}
}
