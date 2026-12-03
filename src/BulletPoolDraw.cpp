#include "BulletPoolFrame.hpp"
#include "AnmManager.hpp"
#include "AngleMath.hpp"
#include "GameThreadHelpers.hpp"

namespace th128 {
namespace {
inline void SetDrawAngle(AnmVm &vm, float angle)
{
    vm.flags |= 4U;
    vm.unknown02C = angle;
}

inline void SetDrawScale(AnmVm &vm, float x, float y)
{
    vm.flags |= 8U;
    vm.scale2X = x;
    vm.scale2Y = y;
}

inline void SetDrawPosition(AnmVm &vm, const ZunVec3 &position)
{
    vm.secondaryPosition.x = (float)(position.x + 128.0 + 192.0);
    vm.secondaryPosition.y = (float)(position.y + 16.0);
    vm.secondaryPosition.z = position.z;
}
}

int BulletPoolFrame::Draw()
{
    BulletFrameOwner **head = heads;
    for (int i = 0; i < 6; ++head, ++i) {
        for (BulletFrameOwner *entry = *head; entry != 0; entry = entry->nextInLayer) {
            if (entry->shadow.flags & 1U) {
                SetDrawPosition(entry->shadow, entry->position);
                if (entry->shadow.flags & 0x40000000U) {
                    SetDrawAngle(entry->shadow, AddAngles(entry->heading, 1.57079632679f));
                }
                if (entry->flags & 0x40U) {
                    const float scale = entry->scale;
                    SetDrawScale(entry->shadow, scale, scale);
                }
                entry->shadow.Draw(g_AnmManager);
            }

            SetDrawPosition(entry->animation, entry->position);
            if (entry->animation.flags & 0x40000000U) {
                SetDrawAngle(entry->animation, AddAngles(entry->heading, 1.57079632679f));
            }
            if (entry->flags & 0x40U) {
                const float scale = entry->scale;
                SetDrawScale(entry->animation, scale, scale);
            }
            entry->animation.Draw(g_AnmManager);
        }
    }
    return 1;
}

int __fastcall Ow22BulletDraw(void *arg)
{
    if (g_GtGameThread != 0 && (g_GtGameThread->flags60 & 4U)) return 1;
    return static_cast<BulletPoolFrame *>(arg)->Draw();
}
}
