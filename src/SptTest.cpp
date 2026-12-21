#include "SptTest.hpp"
#include "ChainCallbackAdapters.hpp"
#include "CleanSmallWaveC.hpp"
#include "DebugMenu.hpp"
#include "LowFpuWaveC.hpp"
#include "Spt.hpp"

#include <stdlib.h>
#include <string.h>

namespace th128 {
namespace {
__forceinline bool Direction(unsigned char mask) {
    return (reinterpret_cast<const unsigned char &>(g_DebugMenuInput.state.triggerMask) & mask) ||
        (reinterpret_cast<const unsigned char &>(g_DebugMenuInput.state.repeatMask) & mask);
}

__forceinline void SelectCursor(MenuCursor &cursor, int selection) {
    if (cursor.count != 0)
        cursor.value = selection >= cursor.count ? cursor.count - 1 : (selection < 0 ? 0 : selection);
    else
        cursor.value = selection;
}
}

int ScoreRecordView::Update() {
    switch (state) {
    case 0: {
        reinterpret_cast<CscLineArray *>(this)->FreeLines();
        WIN32_FIND_DATAA data;
        int count = 0;
        HANDLE handle = FindFirstFileA("../../data/*.ecl", &data);
        if (handle != INVALID_HANDLE_VALUE) {
            do {
                ++count;
            } while (FindNextFileA(handle, &data));
        }
        FindClose(handle);
        fileCount = count;
        if (count != 0) {
            files = static_cast<char **>(malloc(count * sizeof(*files)));
            handle = FindFirstFileA("../../data/*.ecl", &data);
            for (int i = 0; i < count; ++i) {
                files[i] = static_cast<char *>(malloc(strlen(data.cFileName) + 1));
                strcpy(files[i], data.cFileName);
                if (!FindNextFileA(handle, &data))
                    break;
            }
            FindClose(handle);
        }
        tab.count = 3;
        tab.wraps = 1;
        SelectCursor(tab, 0);
        file.count = count;
        file.wraps = 1;
        SelectCursor(file, 0);
        sub.count = 1;
        sub.wraps = 1;
        SelectCursor(sub, 0);
        state = 1;
        positionX = 0.0f;
        positionY = 32.0f;
        positionZ = 0.0f;
        timer = 1000;
        break;
    }
    case 1:
        tab.previous = tab.value;
        if (Direction(0x20))
            tab.Move(1);
        if (Direction(0x10))
            tab.Move(-1);
        switch (tab.value) {
        case 0:
            file.previous = file.value;
            if (Direction(0x80))
                file.Move(1);
            if (Direction(0x40))
                file.Move(-1);
            if (g_DebugMenuInput.state.triggerMask & 0x80201u) {
                flags &= ~2u;
                worker.Start(reinterpret_cast<ThreadStartRoutine>(ScoreRecordListDraw), this);
                state = 2;
            }
            break;
        case 1:
            if (resource == NULL)
                break;
            sub.previous = sub.value;
            if (Direction(0x80))
                sub.Move(1);
            if (Direction(0x40))
                sub.Move(-1);
            if (g_DebugMenuInput.state.field10 & 0x80201u) {
                if (vm != NULL) {
                    delete vm;
                    vm = NULL;
                }
                // Share the matching resource factory and the six-slot VM view.
                const char *name = resource->subs[sub.value].name;
                vm = reinterpret_cast<SptInf *>(reinterpret_cast<LfcSptResourceInf *>(resource)->CreateVm(name));
                state = 4;
            }
            break;
        case 2:
            if (g_DebugMenuInput.state.triggerMask & 0x80201u)
                g_FrameEffectMode.SetMode558(3);
            break;
        }
        break;
    case 4:
        reinterpret_cast<EclRunVm *>(vm)->RunAllContexts(1.0f);
        if (vm == NULL || vm->activeContext->curInstr == NULL) {
            delete vm;
            vm = NULL;
            state = 1;
        }
        break;
    }
    return 1;
}
}
