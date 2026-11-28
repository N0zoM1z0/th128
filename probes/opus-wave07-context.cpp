#include "../src/OpusWave07.hpp"

extern void *g_Ow7Escape[2];

__declspec(noinline) float Ow7ProbeAngleCallerA(th128::Ow7Player *p, th128::Ow7Vec2 *v) {
    return p->AngleToPoint(v) + p->AngleToPoint(v + 1);
}

__declspec(noinline) float Ow7ProbeAngleCallerB(th128::Ow7Player *p, th128::Ow7Vec2 *v) {
    return p->AngleToPoint(v + 2);
}

extern "C" int __stdcall OpusWave07Probe(th128::Ow7Bullet *b0, th128::Ow7Bullet *b1, th128::Ow7Player *p, th128::Ow7Vec2 *v) {
    g_Ow7Escape[0] = (void *)&th128::Ow7AngleFromPointToPlayer;
    g_Ow7Escape[1] = (void *)&Ow7ProbeAngleCallerB;
    int r = b0->ReflectLeftWall();
    r += b1->ReflectLeftWall();
    r += b0->ReflectRightWall();
    r += b1->ReflectRightWall();
    float f = Ow7ProbeAngleCallerA(p, v);
    f += Ow7ProbeAngleCallerB(p, v);
    f += th128::Ow7AngleFromPointToPlayer(v);
    f += th128::Ow7AngleFromPointToPlayer(v + 2);
    return r + (int)f;
}
