#include "DebugMenu.hpp"
#include "CleanBatchD.hpp"
#include "OpusWave14.hpp"
#include "EnemyMgrMathHelpers.hpp"
#include "EnemySpawn.hpp"
#include "GuiDialogHelpers.hpp"
#include "SupervisorPauseHelpers.hpp"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
namespace th128 {
// Independently reviewed global-destruction and GUI-rebuild boundaries.
void DestroyDebugBullets();
void DestroyDebugItems();
void DestroyDebugText();
void DestroyDebugEnemies();
void RebuildFrameGui();
void ResetFramePlayerState();
namespace {
inline void DisableChains(DebugChainOwner *owner)
{
    if (owner->calcElement != 0) owner->calcElement->flags &= ~2u;
    if (owner->drawElement != 0) owner->drawElement->flags &= ~2u;
}
__forceinline void SetCursor(MenuCursor *cursor, int value)
{
    if (cursor->count != 0)
        cursor->value = (value >= cursor->count) ? cursor->count - 1 : (value < 0 ? 0 : value);
    else
        cursor->value = value;
}
}
int DebugMenu::Update()
{
    switch (state) {
    case 0: {
        reinterpret_cast<EffPtrArray *>(this)->FreeAll();
        WIN32_FIND_DATAA findData;
        int count = 0;
        HANDLE handle = FindFirstFileA("../../data/*.ecl", &findData);
        if (handle != INVALID_HANDLE_VALUE) {
            do { ++count; } while (FindNextFileA(handle, &findData));
        }
        FindClose(handle);
        fileCount = count;
        if (count != 0) {
            files = static_cast<char **>(malloc(count * sizeof(char *)));
            handle = FindFirstFileA("../../data/*.ecl", &findData);
            for (int i = 0; i < count; ++i) {
                files[i] = static_cast<char *>(malloc(strlen(findData.cFileName) + 1));
                strcpy(files[i], findData.cFileName);
                if (!FindNextFileA(handle, &findData)) break;
            }
            FindClose(handle);
        }
        column.count = 3;
        column.wraps = 1;
        SetCursor(&column, 0);
        file.count = count;
        file.wraps = 1;
        SetCursor(&file, 0);
        subroutine.count = 1;
        subroutine.wraps = 1;
        SetCursor(&subroutine, 0);
        state = 1;
        field7B0 = 0.0f;
        field7B4 = 32.0f;
        field7B8 = 0.0f;
        field7BC = 1000;
        break;
    }
    case 1:
        column.previous = column.value;
        if ((g_DebugMenuInput.state.triggerMask & 0x20u) || (g_DebugMenuInput.state.repeatMask & 0x20u)) column.Move(1);
        if ((g_DebugMenuInput.state.triggerMask & 0x10u) || (g_DebugMenuInput.state.repeatMask & 0x10u)) column.Move(-1);
        switch (column.value) {
        case 0:
            file.previous = file.value;
            if ((g_DebugMenuInput.state.triggerMask & 0x80u) || (g_DebugMenuInput.state.repeatMask & 0x80u)) file.Move(1);
            if ((g_DebugMenuInput.state.triggerMask & 0x40u) || (g_DebugMenuInput.state.repeatMask & 0x40u)) file.Move(-1);
            if (g_DebugMenuInput.state.triggerMask & 0x80201u) {
                GdGuiObj::DestroyGlobal();
                SpPlayer::DestroyGlobal();
                DestroyDebugBullets();
                DestroyDebugItems();
                DestroyDebugText();
                DestroyDebugEnemies();
                flags7C0 &= ~2u;
                worker.Start(reinterpret_cast<ThreadStartRoutine>(DebugMenuLoadThread), this);
                state = 2;
            }
            break;
        case 1:
            if (g_DebugMenuEnemies == 0) break;
            subroutine.previous = subroutine.value;
            if ((g_DebugMenuInput.state.triggerMask & 0x80u) || (g_DebugMenuInput.state.repeatMask & 0x80u)) subroutine.Move(1);
            if ((g_DebugMenuInput.state.triggerMask & 0x40u) || (g_DebugMenuInput.state.repeatMask & 0x40u)) subroutine.Move(-1);
            if (g_DebugMenuInput.state.field10 & 0x80201u) {
                EnablePlayerAndRebuildOptions();
                ResetFramePlayerState();
                reinterpret_cast<CardChainPair *>(g_DebugMenuBullets)->EnableBoth();
                Ow14ResetBulletManager();
                EmEnemyMgr::EnableBoth();
                ClearEnemyControl(reinterpret_cast<EnemyClearManager *>(g_DebugMenuEnemies));
                RebuildFrameGui();
                reinterpret_cast<CardChainPair *>(g_EffItemMgr)->EnableBoth();
                EffItemMgrMini::ResetPool();
                EspSpawnData data;
                memset(&data, 0, sizeof(data));
                data.pos.x = 0.0f;
                data.pos.y = 0.0f;
                data.pos.z = 0.0f;
                data.hp = 10000;
                SpawnEnemy(g_DebugMenuEnemies->scripts->subs[subroutine.value].name, &data);
                state = 4;
            }
            break;
        case 2:
            if (g_DebugMenuInput.state.triggerMask & 0x80201u) g_FrameEffectMode.SetMode558(3);
            break;
        }
        break;
    case 4: {
        unsigned int buttons = g_DebugMenuInput.currentButtons;
        unsigned int previous = g_DebugMenuInput.state.curMask;
        g_DebugMenuInput.state.curMask = buttons;
        g_DebugMenuInput.state.prevMask = previous;
        g_DebugMenuInput.state.UpdateRepeatMasks();
        g_DebugMenuInput.state.outTrigger = g_DebugMenuInput.state.triggerMask;
        if (g_DebugMenuInput.state.triggerMask & 0x100u) {
            DisableChains(reinterpret_cast<DebugChainOwner *>(g_PlayerStageReset));
            ResetFramePlayerState();
            DisableChains(g_DebugMenuBullets);
            Ow14ResetBulletManager();
            DisableChains(g_DebugMenuEnemies);
            ClearEnemyControl(reinterpret_cast<EnemyClearManager *>(g_DebugMenuEnemies));
            EffItemMgrMini *items = g_EffItemMgr;
            DisableChains(reinterpret_cast<DebugChainOwner *>(items));
            memset(items->pool, 0, sizeof(items->pool));
            items->field1CAB18 = 0;
            items->field1CAB20 = 0;
            state = 1;
        }
        break;
    }
    }
    return 1;
}
// The target entry ends in plain RET. Its cast at Start preserves this
// observed cdecl boundary; the native thread-entry contract remains open.
unsigned int DebugMenuLoadThread()
{
    LoadDebugMenuScript();
    return 0;
}
}
int __fastcall CbdCb411bb0(void *owner)
{
    return static_cast<th128::DebugMenu *>(owner)->Update();
}
