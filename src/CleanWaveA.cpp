#include "CleanWaveA.hpp"

namespace th128 {

void __stdcall CwaDecodeFreeze(int *outWhole, int *outFrac) {
    int raw = g_CwaGameGlobals->encodedFreeze;
    int q = raw / 100;
    int r = raw % 100;
    int whole = (q % 1000 + 934) % 1000;
    int frac = (r + 67) % 100;
    if (raw / 100000 - 22 != whole + frac) {
        *outWhole = 999;
        *outFrac = 99;
        return;
    }
    int raw2 = g_CwaGameGlobals->encodedFreeze;
    int q2 = raw2 / 100;
    int r2 = raw2 % 100;
    *outWhole = (q2 % 1000 + 934) % 1000;
    *outFrac = (r2 + 67) % 100;
}

void CwaUpdateStripVertices(CwaStripMesh *mesh) {
    if (mesh->rowCount == 0) {
        return;
    }
    CwaVertex28 *src = mesh->vertices;
    for (int y = 0; y < mesh->rowCount - 1; y++) {
        CwaVertex28 *dst = mesh->vms[y]->vertices;
        for (int x = 0; x < mesh->colCount; x++, dst += 2, src += 1) {
            dst[0] = src[0];
            dst[1] = src[mesh->colCount];
        }
    }
}

void __stdcall CwaSpawnPopupNumber(const CwaVec3 *pos, int value, int color) {
    CwaPopupMgr *mgr = g_CwaPopupMgr;
    if (mgr->cursor >= 10) {
        mgr->cursor = 0;
    }
    CwaPopupEntry *p = &mgr->popups[mgr->cursor];
    p->active = 1;
    int len = 0;
    if (value >= 0) {
        while (value != 0) {
            p->digits[len++] = (unsigned char)(value % 10);
            value /= 10;
        }
        if (len == 0) {
            p->digits[0] = 0;
            len = 1;
        }
    } else {
        p->digits[0] = 10;
        len = 1;
    }
    p->digitCount = (unsigned char)len;
    p->color = color;
    p->timer.Reset(0);
    p->pos = *pos;
    mgr->cursor++;
}

int CwaBulletStartCancel(CwaBullet *b) {
    if (b->state != 2 && b->state != 1) {
        return 0;
    }
    b->state = 5;
    b->timer.Reset(0);
    return 1;
}

void CwaBgJumpToLabel(int labelId) {
    CwaBgMgr *mgr = g_CwaBgMgr;
    CwaBgIns *ins = mgr->scriptStart;
    while (ins->time >= 0) {
        if (ins->opcode == 0x10 && ins->arg0 == labelId) {
            ins = (CwaBgIns *)((char *)ins + ins->size);
            mgr->curIns = ins;
            mgr->timer.Reset(mgr->curIns->time);
            return;
        }
        ins = (CwaBgIns *)((char *)ins + ins->size);
    }
}

void __stdcall CwaCleanupEnemies(CwaEnemyMgr *mgr) {
    for (int i = 0; i < 8; i++) {
        int id = g_CwaAnmMgr->slotIds[i];
        for (CwaListNode *n = g_CwaAnmMgr->worldList; n != 0; ) {
            CwaListNode *next = n->next;
            CwaAnmVm *vm = (CwaAnmVm *)n->data;
            if (vm->slotId == id) {
                vm->flags4B0 |= 0x20000000U;
            }
            n = next;
        }
        for (CwaListNode *n = g_CwaAnmMgr->uiList; n != 0; ) {
            CwaListNode *next = n->next;
            CwaAnmVm *vm = (CwaAnmVm *)n->data;
            if (vm->slotId == id) {
                vm->flags4B0 |= 0x20000000U;
            }
            n = next;
        }
    }
    for (CwaListNode *n = mgr->enemyList; n != 0; ) {
        CwaListNode *next = n->next;
        CwaEnemyBase *e = (CwaEnemyBase *)n->data;
        if (e != 0) {
            e->V5(1);
        }
        n = next;
    }
    mgr->fieldC4 = 0;
    mgr->field5C = 0;
    if (mgr->chain1 != 0) {
        mgr->chain1->flags &= ~2U;
    }
    if (mgr->chain2 != 0) {
        mgr->chain2->flags &= ~2U;
    }
}

int CwaStageUpdateBg(CwaStage *stage) {
    for (int i = 0; i < stage->header->count; i++) {
        CwaBgObj *obj = stage->objects[i];
        if ((obj->flags & 1) == 0) {
            continue;
        }
        int alive = 0;
        for (CwaBgPart *p = &obj->firstPart; p->type >= 0; p = (CwaBgPart *)((char *)p + p->size)) {
            CwaAnmVm *vm = &stage->vmArray[p->vmIndex];
            vm->Update();
            if (vm->alive != 0) {
                alive++;
            }
        }
        if (alive == 0) {
            obj->flags &= ~1U;
        }
    }
    return 0;
}

static inline int CwaIsVmValid(CwaAnmVm *vm) {
    if (vm->resPtr == 0) return 0;
    int slot = vm->resPtr->slot;
    if (slot < 0) return 0;
    CwaAnmEntry *e = g_CwaAnmMgr->entries[slot];
    if (e == 0) return 0;
    return e->valid != 0;
}

void CwaBroadcastInterrupt(CwaAnmVm *vms, unsigned int count, short interrupt) {
    for (unsigned int i = 0; i < count; i++, vms++) {
        if (CwaIsVmValid(vms)) {
            if (vms->onInterrupt != 0) {
                vms->onInterrupt(vms, interrupt);
            }
            vms->pendingInterrupt = interrupt;
        }
    }
}

} // namespace th128
