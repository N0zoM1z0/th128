#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmVm.hpp"
#include "AnmVmView.hpp"
#include "MotionPopupHelpers.hpp"
#include "Supervisor.hpp"
#include "ZeroCallMedium8.hpp"

namespace th128 {
namespace {
struct PopupDrawPanel
{
    unsigned char unknown000[0x10];
    Zc8AnmLoaded *resource;                     // +0x010
    int nextEntry;
    AnmVm vm;                                   // +0x018
    NumericPopupEntry entries[13];              // +0x500
};

struct PopupDrawPlayer
{
    unsigned char unknown000[0xECC];
    float x;                                    // +0xECC
    float y;                                    // +0xED0
};

__forceinline void DisableFog(AnmFogState &fog)
{
    if (fog.enabled != 0) {
        g_AnmManager->FlushSpriteBatch();
        fog.enabled = 0;
        fog.device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
}

__forceinline void SetDigitSprite(PopupDrawPanel *panel, AnmVm *vm, int index)
{
    Zc8SpriteDesc *const sprite = &panel->resource->sprites[index];
    Zc8AnmVm *const view = reinterpret_cast<Zc8AnmVm *>(vm);
    view->sprite = sprite;
    view->uv84 = view->uv94 = sprite->u0;
    view->uv8c = view->uv9c = sprite->u1;
    view->uv88 = view->uv90 = sprite->v0;
    view->uv98 = view->uvA0 = sprite->v1;
}
}

extern PopupDrawPlayer *g_PopupDrawPlayer;      // 0x004B8A80

// 0x00443CB0: draw the floating score numbers, fading them near the player.
int __stdcall DrawSoundTestPanel(void *object)
{
    PopupDrawPanel *const panel = reinterpret_cast<PopupDrawPanel *>(object);
    NumericPopupEntry *entry = panel->entries;
    if ((g_Supervisor.textureFormatFlags & 4) == 0)
        DisableFog(*reinterpret_cast<AnmFogState *>(
            reinterpret_cast<unsigned char *>(&g_Supervisor) + 8));

    AnmVm *const vm = &panel->vm;
    for (int i = 0; i < 13; ++i, ++entry)
    {
        if (!entry->active)
            continue;
        float advance;
        if (entry->timer.current < 8)
            advance = (float)(8.0 / entry->timer.currentF);
        else
            advance = 8.0f;
        panel->vm.position.x =
            (float)(entry->position.x - entry->digitCount * advance * 0.5 + 128.0 + 192.0);
        panel->vm.position.y = (float)(entry->position.y + 16.0);
        panel->vm.color = entry->style;

        const float dx = g_PopupDrawPlayer->x - entry->position.x;
        const float dy = g_PopupDrawPlayer->y - entry->position.y;
        const int distance = (int)(dx * dx + dy * dy);
        int alpha;
        if (distance > 0x4000)
            alpha = 0xD0;
        else if (distance > 0x1000)
            alpha = (distance - 0x1000) * 0xA0 / 0x3000 + 0x30;
        else
            alpha = 0x30;

        const unsigned char *digit = entry->digits + entry->digitCount - 1;
        for (int left = entry->digitCount; left > 0; --left, --digit)
        {
            if (entry->timer.current >= 0x34 && *digit != 10)
            {
                if (entry->timer.current < 0x38)
                    SetDigitSprite(panel, vm, *digit + 207);
                else
                    SetDigitSprite(panel, vm, *digit + 217);
            }
            else
                SetDigitSprite(panel, vm, *digit + 196);
            reinterpret_cast<unsigned char *>(&panel->vm.color)[3] = (unsigned char)alpha;
            vm->uvScrollX =
                reinterpret_cast<Zc8SpriteDesc *>(panel->vm.anmFileEntry)->w;
            vm->flags |= 8;
            BuildAnmVmViewCornersMode0(vm, &g_AnmSpriteVertices[0].x,
                &g_AnmSpriteVertices[1].x, &g_AnmSpriteVertices[2].x,
                &g_AnmSpriteVertices[3].x);
            AnmDrawLeaf::SubmitSprite(g_AnmManager, vm, 1);
            panel->vm.position.x = panel->vm.position.x + advance;
        }
    }
    return 1;
}
}
