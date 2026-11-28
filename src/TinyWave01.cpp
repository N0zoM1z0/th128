#include "TinyWave01.hpp"

namespace th128 {

char *Tw1DecryptString(const char *src) {
    char *dst = g_Tw1DecryptBuf;
    unsigned char key = 0x77;
    unsigned char step = 7;
    unsigned char c;
    do {
        c = (unsigned char)(*src ^ key);
        *dst = (char)c;
        src++;
        dst++;
        key += step;
        step += 0x10;
    } while (c != 0);
    return g_Tw1DecryptBuf;
}

int Tw1CalcMotivationTier() {
    int q = g_Tw1Score4B4CDC / 100;
    return q - (q % 10);
}

int Tw1FillVertexColors(Tw1Vertex28 *verts, Tw1Vm3F0 *vm, int count) {
    for (int i = 0; i < count; i++) {
        verts[i].color = vm->color;
    }
    return 0;
}

int Tw1ClampCursor(Tw1Menu *m, int val) {
    if (m->count == 0) {
        m->cur = val;
        return val;
    }
    if (val >= m->count) {
        m->cur = m->count - 1;
        return m->count - 1;
    }
    if (val < 0) {
        val = 0;
    }
    m->cur = val;
    return val;
}

void Tw1SyncHighScore() {
    int s = g_Tw1CurScore;
    g_Tw1Gui->dispScore = s;
    if (g_Tw1HighScore < s) {
        g_Tw1HighScore = s;
    }
}

void Tw1SetInterrupt(Tw1Enemy *e, int idx, int time, int sub) {
    e->interrupts[idx].time = time;
    e->interrupts[idx].hpSub = sub;
    e->interrupts[idx].timeSub = sub;
}

void Tw1AddPixelColor(unsigned int *sums, const Tw1Pixel8888 *px, unsigned int *count) {
    if (px->a != 0) {
        sums[0] += px->r;
        unsigned char g = px->g;
        unsigned char b = px->b;
        sums[1] += g;
        sums[2] += b;
        ++*count;
    }
}

int Tw1BulletMgrTickGate(void *self) {
    if (g_Tw1GameState != 0 && (g_Tw1GameState->flags60 & 4) != 0) {
        return 1;
    }
    return Tw1BulletMgrTick(self);
}

int Tw1LaserMgrTickGate(void *self) {
    if (g_Tw1GameState != 0 && (g_Tw1GameState->flags60 & 4) != 0) {
        return 1;
    }
    return Tw1LaserMgrTick(self);
}

int Tw1ItemMgrTickGate() {
    if (g_Tw1GameState != 0 && (g_Tw1GameState->flags60 & 4) != 0) {
        return 1;
    }
    return Tw1ItemMgrTick();
}

char *Tw1ResetLogBuf() {
    g_Tw1LogBuf[0] = 0;
    g_Tw1LogFlag = 0;
    g_Tw1LogPtr = g_Tw1LogBuf;
    return g_Tw1LogBuf;
}

void Tw1Vec3iSub(const Tw1Vec3i *b, const Tw1Vec3i *a, Tw1Vec3i *out) {
    out->x = a->x - b->x;
    int y = a->y - b->y;
    int z = a->z - b->z;
    out->y = y;
    out->z = z;
}

void Tw1Vec3iAdd(const Tw1Vec3i *a, const Tw1Vec3i *b, Tw1Vec3i *out) {
    out->x = a->x + b->x;
    int y = a->y + b->y;
    int z = a->z + b->z;
    out->y = y;
    out->z = z;
}

void Tw1Zero8Dwords(int *p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
}

void *Tw1AnmAllocQuad(Tw1AnmMgr *mgr) {
    void *p = mgr->quadPtr;
    mgr->quadCount++;
    mgr->quadPtr = (char *)p + 0xA8;
    return p;
}

void Tw1SetBit3(Tw1Flags90 *o, int v) {
    o->f.b3 = v;
}

void Tw1SetBit1A(Tw1Flags90 *o, int v) {
    o->f.b1 = v;
}

void Tw1SetBit1B(Tw1Flags438EC *o, int v) {
    o->f.b1 = v;
}

void Tw1Vec2iAddAssign(Tw1Vec2i *lhs, const Tw1Vec2i *rhs, Tw1Vec2i *out) {
    lhs->x += rhs->x;
    lhs->y += rhs->y;
    *out = *lhs;
}

void Tw1Vec2iAssign(Tw1Vec2i *lhs, const Tw1Vec2i *rhs, Tw1Vec2i *out) {
    *lhs = *rhs;
    *out = *lhs;
}

void Tw1Vec2iScale(int s, const Tw1Vec2i *in, Tw1Vec2i *out) {
    int x = in->x;
    int y = in->y;
    out->x = x * s;
    out->y = y * s;
}

int Tw1CheckStageMode() {
    unsigned char m = g_Tw1StageMode;
    if (m != 2 && m != 1) {
        return -1;
    }
    return 0;
}

void Tw1UnpackRgbBytes(const unsigned char *rgb, Tw1Vec3i *out) {
    out->z = rgb[2];
    out->y = rgb[1];
    out->x = rgb[0];
}

void Tw1SaveGlobalPair10(Tw1PairObj *o) {
    o->a10 = g_Tw1PairA;
    o->b14 = g_Tw1PairB;
}

void Tw1SaveGlobalPair18(Tw1PairObj *o) {
    o->a18 = g_Tw1PairA;
    o->b1C = g_Tw1PairB;
}

} // namespace th128
