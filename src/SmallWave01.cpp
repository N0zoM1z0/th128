#include "SmallWave01.hpp"

namespace th128 {

void Sw1UnlinkEnemy(Sw1Enemy *e) {
    Sw1EnemyMgr *mgr = g_Sw1EnemyMgr;
    Sw1Node *n = &e->node;
    if (mgr->head == n) {
        mgr->head = n->next;
    }
    if (mgr->tail == n) {
        mgr->tail = n->prev;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (n->prev != 0) {
        n->prev->next = n->next;
    }
    n->next = 0;
    n->prev = 0;
    mgr->count--;
}

void Sw1Fill4444(unsigned int rgb) {
    unsigned int c = (((rgb >> 12) & 0xF) | (((rgb >> 20) & 0xF) << 4)) << 4 | ((rgb >> 4) & 0xF);
    unsigned short *dst = g_Sw1ImgPixels;
    for (int i = 0; i < g_Sw1ImgSize; i += 2, dst++) {
        *dst = (unsigned short)c;
    }
}

void Sw1InitChainPair(Sw1ChainPair *p) {
    p->a.Init();
    p->b.flags &= ~1U;
    p->b.f08 = 0;
    p->b.f0C = 0;
    p->b.f10 = 0;
    p->b.f00 = 0;
    p->b.self = &p->b;
    p->b.f18 = 0;
    p->b.f1C = 0;
    p->f4C = 0;
}

int Sw1IsAnmVmValid(Sw1AnmVm *vm) {
    Sw1AnmResRef *ref = vm->resPtr;
    Sw1AnmMgr *mgr = g_Sw1AnmMgr;
    if (ref == 0) {
        return 0;
    }
    int slot = ref->slot;
    if (slot < 0) {
        return 0;
    }
    if (mgr->entries[slot] == 0) {
        return 0;
    }
    return mgr->entries[slot]->valid != 0;
}

void __fastcall Sw1SetBossTimer(int sec, int unused, int frac) {
    (void)unused;
    Sw1Gui *g = g_Sw1Gui;
    g->bossSec = (sec > 99) ? 99 : sec;
    g->bossFrac = (sec > 99) ? 99 : frac;
}

Sw1Vec2i *Sw1Div100Vec2(Sw1Vec2i *out, const Sw1Vec2i *in) {
    int x = in->x;
    int y = in->y;
    out->x = x / 100;
    out->y = y / 100;
    return out;
}

void Sw1InitReplayHeader(Sw1ReplayHeader *h) {
    h->verAll = 0;
    h->f08 = 0;
    h->f0C = 0;
    h->f14 = 0;
    h->f18 = 0;
    h->f1C = 0;
    h->f20 = 0;
    h->magic = 0x72383231U;
    h->ver = 2;
    h->f10 = 0x100;
}

static inline Sw1AnmVm *Sw1FindChildVm(Sw1AnmVm *root, int childId) {
    for (Sw1AnmListNode *n = (Sw1AnmListNode *)&root->children; n != 0; n = n->next) {
        Sw1AnmVm *vm = n->vm;
        if (vm->childId == childId || (childId == -1 && vm != root)) {
            return vm;
        }
    }
    return 0;
}

void Sw1SelectChildSetBit2(Sw1UiObj *obj, int childId) {
    Sw1AnmVm *vm = Sw1FindAnmVm(g_Sw1AnmMgr, obj->vmId);
    if (vm == 0) {
        obj->vmId = 0;
    }
    Sw1AnmVm *target = Sw1FindChildVm(vm, childId);
    target->flags4B0 |= 2U;
}

void Sw1SelectChildClrBit2(Sw1UiObj2 *obj, int idx, int childId) {
    Sw1AnmVm *vm = Sw1FindAnmVm(g_Sw1AnmMgr, obj->vmIds[idx]);
    if (vm == 0) {
        obj->vmIds[idx] = 0;
    }
    Sw1AnmVm *target = Sw1FindChildVm(vm, childId);
    target->flags4B0 &= ~2U;
}

const char *Sw1CopySjisLine(const char *src, char *dst, int maxLen) {
    memset(dst, 0, maxLen);
    while (*src != '\n' && *src != '\r' && maxLen != 0) {
        unsigned char c = (unsigned char)*src;
        *dst++ = *src;
        if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) {
            src++;
            maxLen--;
            *dst++ = *src;
        }
        src++;
        maxLen--;
    }
    while (*src == '\n' || *src == '\r') {
        src++;
    }
    return src;
}

void Sw1SyncSupFlagsA() {
    g_Sw1SupFlags.bit10 = 0;
    g_Sw1SupFlags.bit11 = 0;
    Sw1ReadSupCfg(&g_Sw1SupCfg);
    g_Sw1SupFlags.bit10 = (g_Sw1SupCfg.flag20 != 0);
    g_Sw1SupFlags.bit11 = (g_Sw1SupCfg.flag24 != 0);
}

void Sw1SyncSupFlagsB() {
    g_Sw1SupFlags.bit10 = 0;
    g_Sw1SupFlags.bit11 = 0;
    Sw1ReadSupCfg(&g_Sw1SupCfg);
    g_Sw1SupFlags.bit10 = (g_Sw1SupCfg.flag20 != 0);
    g_Sw1SupFlags.bit11 = (g_Sw1SupCfg.flag24 != 0);
}

Sw1ItemObj::Sw1ItemObj() {
    memset(this, 0, sizeof(*this));
    ptr18A0 = &field151C;
    self1518 = this;
    node.entry = this;
    node.next = 0;
    node.prev = 0;
}

void *Sw1GetEclIntPtrFromEnemy(Sw1EnemyData *d) {
    Sw1EclCtx *ctx = d->vm->ctx;
    Sw1EclIns *ins = ctx->ins;
    if ((ins->flags & 1) != 0) {
        int arg = ins->arg0;
        if (arg >= 0) {
            return ctx->stack.GetPtr(arg);
        }
        return ctx->host->GetGlobalVarPtr(arg);
    }
    return 0;
}

void *Sw1GetEclIntPtr(Sw1EclVm *vm) {
    Sw1EclCtx *ctx = vm->ctx;
    Sw1EclIns *ins = ctx->ins;
    if ((ins->flags & 1) != 0) {
        int arg = ins->arg0;
        if (arg >= 0) {
            return ctx->stack.GetPtr(arg);
        }
        return ctx->host->GetGlobalVarPtr(arg);
    }
    return 0;
}

int Sw1EnemyTickGate(Sw1Enemy *e) {
    Sw1GameState *gs = g_Sw1GameState;
    if (gs == 0) {
        return 1;
    }
    unsigned int f = gs->flags60;
    if (((f >> 2) | f) & 1) {
        return 1;
    }
    if ((f & 0x400) != 0) {
        return 1;
    }
    if ((f & 2) != 0) {
        return 1;
    }
    return Sw1EnemyTickImpl(e);
}

} // namespace th128
