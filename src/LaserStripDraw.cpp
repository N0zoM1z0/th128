#include "AngleMath.hpp"
#include "AnmDraw.hpp"
#include "AnmDrawStrip.hpp"
#include "AnmManager.hpp"
#include "LaserStripDraw.hpp"
#include "Supervisor.hpp"
#include "ZunMath.hpp"

#include <d3d9.h>

namespace th128 {
// 0x004327F0: the beam body is drawn first and fills the depth buffer, then the
// one-unit strips run along it under a less-than depth test.
int LaserStripDraw::Draw()
{
    g_AnmManager->FlushSpriteBatch();
    g_Supervisor.d3dDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);

    ZunVec3 base;
    base.x = (float)(position.x + 128.0 + 192.0);
    base.y = (float)(position.y + 16.0);
    base.z = position.z;

    ZunVec3 edge;
    edge.SetPolarXY(NormalizeAngle((float)(angle + 1.5707963705062866)), (float)(width * 0.5));
    base.x += edge.x;
    base.y += edge.y;
    base.z = edge.z + base.z;
    edge.SetPolarXY(NormalizeAngle(angle), bodyOffset);
    base.x += edge.x;
    base.y += edge.y;
    base.z = edge.z + base.z;
    edge.SetPolarXY(NormalizeAngle((float)(angle - 1.5707963705062866)), 1.0f);

    AnmDrawLeaf::ApplyState(&body, g_AnmManager);
    g_AnmManager->FlushSpriteBatch();
    g_Supervisor.d3dDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESS);

    int index = 0;
    float across = 0.0f;
    while (across < width) {
        if (stripLengths[index] > 0.0f) {
            ZunVec3 start;
            start.SetPolarXY(NormalizeAngle(angle), stripOffsets[index]);
            const ZunVec3 shifted = {start.x + base.x, start.y + base.y, base.z + start.z};
            start = shifted;
            AnmDrawStrip::CornerRectangle(start.x, start.y, 0.0f, stripLengths[index], 1.3f,
                angle, color);
        }
        base.x += edge.x;
        base.y += edge.y;
        base.z = edge.z + base.z;
        across = (float)(across + 1.0);
        ++index;
    }

    g_AnmManager->FlushSpriteBatch();
    g_Supervisor.d3dDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    g_AnmManager->FlushSpriteBatch();
    g_Supervisor.d3dDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    return 0;
}
}
