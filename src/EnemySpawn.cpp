#include "EnemyActor.hpp"
#include "EnemySpawn.hpp"
#include <string.h>

namespace th128 {

EspEnemy *__stdcall SpawnEnemy(const char *subName, EspSpawnData *data) {
    EspEnemyManager *mgr = g_EspEnemyManager;
    // The spawn fields retain their existing physical view of the constructed actor.
    EspEnemy *e = reinterpret_cast<EspEnemy *>(new EnemyActor(subName));
    e->pos = data->pos;
    e->field5000 = data->field0C;
    e->hp = data->hp;
    e->maxHp = data->hp;
    e->field501C = data->field10;
    e->flags = (e->flags & ~0x100000U) | ((unsigned int)(data->flag20 & 1) << 20);
    e->diffMask = (unsigned char)(1 << g_EspDifficulty);
    memcpy(e->extra, data->extra, sizeof(e->extra));
    e->timer1.Reset(2);
    e->timer2.Reset(0);
    e->field50A8 = 0;
    e->flags = (e->flags & ~0x8000000U) | ((unsigned int)(data->flag27 & 1) << 27);
    e->field13FC = 0;
    e->field11C4 = data->field50;
    if (data->hp >= 1000) {
        e->flags |= 0x80000000U;
    }
    e->field11C8.UpdatePos();
    e->field5050 = (e->field11C0 & 1U) + 3U;
    if (e->field5054 == 0) {
        e->field5054 = 0x58;
        if (e->field13EC == 1) {
            switch (e->field13F0) {
            case 0:
                e->field5054 = 0x58;
                break;
            case 5:
                e->field5054 = 0x55;
                break;
            case 15:
                e->field5054 = 0x5E;
                break;
            case 10:
                e->field5054 = 0x5B;
                break;
            }
        }
        e->field5058 = 0;
    }
    EspListNode *node = &e->listNode;
    if (mgr->listHead == 0) {
        mgr->listHead = node;
    } else {
        EspListNode *tail = mgr->listTail;
        if (tail->next != 0) {
            node->next = tail->next;
            tail->next->prev = node;
        }
        tail->next = node;
        node->prev = tail;
    }
    mgr->count++;
    mgr->listTail = node;
    return e;
}

} // namespace th128
