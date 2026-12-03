#include "BulletFrame.hpp"
#include "BulletHelpers.hpp"
#include "AnmResource.hpp"

extern "C" __declspec(dllimport) th128::IbVec2 *__stdcall D3DXVec2Normalize(
    th128::IbVec2 *, const th128::IbVec2 *);

namespace th128 {
namespace {
struct BulletDelayState {
    unsigned char unknown0000[0x1074];
    ZunTimer timer;                         // +1074
    unsigned char unknown1088[0x20];
    int checkEdgeDirection;                 // +10A8
};

__forceinline void ProjectCorner(float &along, float &cross, const IbVec2 &forward,
    double x, double y, const ZunVec3 &position)
{
    IbVec2 delta((float)(x - position.x), (float)(y - position.y));
    D3DXVec2Normalize(&delta, &delta);
    const float dx = delta.x, dy = delta.y;
    const float a = forward.x, b = forward.y;
    cross = dy * a - dx * b;
    along = dx * a + dy * b;
}
}

// Separate XY polar clone (0x0040CF80), not the shoot-one copy 0x0040D110.
struct BulletEdgeHeading {
    float x, y;
    void SetPolar(float angle, float radius);
};

int BulletFrameOwner::StepExFlag100()
{
    BulletDelayState &delay = *reinterpret_cast<BulletDelayState *>(this);
    delay.timer.Add(-1.0f);
    if (delay.checkEdgeDirection && reinterpret_cast<BulletBoundsCheck *>(&position)->IsOutOfBounds(
            animation.anmFileEntry->spriteWidth, animation.anmFileEntry->spriteHeight))
    {
        BulletEdgeHeading direction;
        direction.SetPolar(heading, 1.0f);
        const IbVec2 &forward = reinterpret_cast<const IbVec2 &>(direction);
        float along[4], cross[4];
        ProjectCorner(along[0], cross[0], forward,
            (-384.0 - animation.anmFileEntry->spriteWidth) * 0.5,
            (-448.0 - animation.anmFileEntry->spriteHeight) * 0.5 + 224.0, position);
        ProjectCorner(along[1], cross[1], forward,
            (384.0 + animation.anmFileEntry->spriteWidth) * 0.5,
            (-448.0 - animation.anmFileEntry->spriteHeight) * 0.5 + 224.0, position);
        ProjectCorner(along[2], cross[2], forward,
            (-384.0 - animation.anmFileEntry->spriteWidth) * 0.5,
            (448.0 + animation.anmFileEntry->spriteHeight) * 0.5 + 224.0, position);
        ProjectCorner(along[3], cross[3], forward,
            (384.0 + animation.anmFileEntry->spriteWidth) * 0.5,
            (448.0 + animation.anmFileEntry->spriteHeight) * 0.5 + 224.0, position);

        // The heading vector is spent after all four projections.
        float &clockwise = direction.y;
        clockwise = -999.0f;
        for (int i = 0; i < 4; ++i)
        {
            if (cross[i] <= 0.0f && clockwise < along[i] && along[i] >= 0.0f)
                clockwise = along[i];
        }
        float counterclockwise = -999.0f;
        for (int i = 0; i < 4; ++i)
        {
            if (cross[i] >= 0.0f && counterclockwise < along[i] && along[i] >= 0.0f)
                counterclockwise = along[i];
        }
        if ((double)clockwise < -998.0 || (double)counterclockwise < -998.0)
            goto Done;
    }
    if (delay.timer.current > 0)
        return 0;
Done:
    exFlags ^= 0x100U;
    return 1;
}

} // namespace th128
