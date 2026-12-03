#include "BulletPoolFrame.hpp"
#include "GameThreadHelpers.hpp"

namespace th128 {
namespace {
inline void AdvancePoolAge(ZunTimer *timer)
{
    timer->previous = timer->current;
    if (*timer->gameSpeed > (double)0.99f && *timer->gameSpeed < 1.01f) {
        ++timer->current;
        timer->currentF = (float)((double)timer->currentF + 1.0);
    } else {
        timer->currentF += *timer->gameSpeed;
        timer->current = (int)timer->currentF;
    }
}
}

int BulletPoolFrame::Update()
{
    activeCount = 0;
    heads[0] = heads[1] = heads[2] = heads[3] = heads[4] = heads[5] = 0;
    tails[0] = tails[1] = tails[2] = tails[3] = tails[4] = tails[5] = 0;
    BulletFrameOwner *entry = entries;
    for (int i = 0; i < 2000; ++entry, ++i) {
        if (entry->state != 0 &&
            ((g_GtGameThread != 0 && (g_GtGameThread->flags60 & 0x400U)) || entry->Update() == 0)) {
            if (heads[entry->layer] != 0)
                tails[entry->layer]->nextInLayer = entry;
            else
                heads[entry->layer] = entry;
            tails[entry->layer] = entry;
            entry->nextInLayer = 0;
            ++activeCount;
            AdvancePoolAge(&entry->age);
        }
    }
    return 1;
}

int __fastcall Ow22BulletCalc(void *arg)
{
    if (g_GtGameThread != 0) {
        unsigned int flags = g_GtGameThread->flags60;
        if (((flags >> 2) | flags) & 1U) return 1;
    }
    return static_cast<BulletPoolFrame *>(arg)->Update();
}
}
