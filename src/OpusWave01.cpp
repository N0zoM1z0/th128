#include "OpusWave01.hpp"

namespace th128 {

void Ow1UnlinkEnemy(Ow1Enemy *enemy) {
    Ow1EnemyManager *mgr = g_Ow1EnemyManager;
    Ow1ListNode *node = &enemy->node;
    if (mgr->head == node) {
        mgr->head = enemy->node.next;
    }
    if (mgr->tail == node) {
        mgr->tail = enemy->node.prev;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
    node->next = 0;
    node->prev = 0;
    mgr->count--;
}

void Ow1CopyStripPairs(Ow1Strip *strip) {
    if (strip->vmCount == 0) {
        return;
    }
    Ow1Vertex28 *src = strip->verts;
    for (int i = 0; i < strip->vmCount - 1; i++) {
        Ow1Vertex28 *dst = strip->vms[i]->verts;
        for (int j = 0; j < strip->vertexCount; j++) {
            *dst = *src;
            dst++;
            *dst = src[strip->vertexCount];
            dst++;
            src++;
        }
    }
}

void __stdcall Ow1SetMode(Ow1ModeOwner *owner, int mode) {
    int old = owner->mode;
    owner->mode = mode;
    owner->prevMode = old;
    owner->modeStep = 0;
    owner->modeTimer.Reset(0);
}

} // namespace th128
