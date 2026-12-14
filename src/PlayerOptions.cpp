#include "PlayerStageReset.hpp"
#include "Supervisor.hpp"
#include "AngleMath.hpp"

namespace th128 {

AnmId PlayerOptionResource::CreateIndicatorVm(int scriptIndex, int initialState) {
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;
    AnmVm *vm = AllocateAnmVm();
    if (initialState >= 0)
        vm->scriptState = initialState;
    vm->stateFlags |= 2u;
    ZunVec3 zero = { 0.0f, 0.0f, 0.0f };
    vm->position = zero;
    BindVmScript(vm, scriptIndex);
    unsigned int value = vm->RegisterWorldVmAtHead().id;
    AnmId id = { value };
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

static __forceinline AnmVm *FindOptionVm(AnmId id) {
    if (id.id == 0)
        return NULL;
    for (AnmVmListNode *node = g_AnmManager->worldVms; node != NULL; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    for (AnmVmListNode *node = g_AnmManager->uiVms; node != NULL; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    return NULL;
}

static __forceinline void DeleteOptionVm(AnmId *id) {
    AnmVm *vm = FindOptionVm(*id);
    if (vm != NULL) {
        vm->flags |= 0x20000000u;
        if (vm->childNode.previous == NULL) {
            for (AnmVmListNode *node = vm->childNode.next; node != NULL; node = node->next)
                node->vm->flags |= 0x20000000u;
        }
    }
    id->id = 0;
}

static __forceinline void StopOptionVm(AnmId id) {
    AnmVm *vm = FindOptionVm(id);
    if (vm != NULL) {
        if (vm->stopCallback != NULL)
            vm->stopCallback(vm, 1);
        vm->currentFrame = 1;
        if (vm->childNode.previous == NULL) {
            for (AnmVmListNode *node = vm->childNode.next; node != NULL; node = node->next) {
                AnmVm *child = node->vm;
                if (child->stopCallback != NULL)
                    child->stopCallback(child, 1);
                child->currentFrame = 1;
            }
        }
    }
}

static __forceinline void PublishMainOptionPositions(PlayerOptionFixedPosition &position, PlayerOptionFixedPosition &previous, const PlayerOptionFixedPosition &value)
{
    position = value;
    const PlayerOptionFixedPosition published = position;
    previous = published;
}

void PlayerStageResetState::RebuildOptions() {
    const int &character = g_PlayerOptionGame.character;
    const int &shotType = g_PlayerOptionGame.shotType;
    const int *starts = g_PlayerOptionPositionStarts[shotType + character * 2];
    int count = g_PlayerOptionGame.power / g_PlayerOptionGame.powerDivisor78;
    if (g_PlayerOptionGauge.GetRank() >= g_PlayerOptionGame.rankThreshold74) {
        for (int i = 0; i < count; ++i) {
            DeleteOptionVm(&options[i].indicatorVm);
            switch (g_PlayerOptionGame.shotType + g_PlayerOptionGame.character * 2) {
            case 0: {
                options[i].indicatorVm = resource->CreateIndicatorVm(14, 12);
                break;
            }
            case 1: {
                options[i].indicatorVm = resource->CreateIndicatorVm(15, 12);
                break;
            }
            case 2: {
                options[i].indicatorVm = resource->CreateIndicatorVm(13, 12);
                break;
            }
            case 3: {
                options[i].indicatorVm = resource->CreateIndicatorVm(14, 12);
                break;
            }
            case 4: {
                options[i].indicatorVm = resource->CreateIndicatorVm(17, 12);
                break;
            }
            case 5: {
                options[i].indicatorVm = resource->CreateIndicatorVm(18, 12);
                break;
            }
            }
        }
    } else {
        for (int i = 0; i < 8; ++i)
            g_AnmManager->StopVmById(options[i].indicatorVm, 1);
    }
    if (previousOptionCount == 0)
        optionAngle = NormalizeAngle(0.0f);
    if (previousOptionCount == count)
        return;
    int i = 0;
    for (; i < count; ++i) {
        options[i].previousPosition = position;
        DeleteOptionVm(&options[i].primaryVm);
        options[i].index = i;
        int &focusedY = options[i].focusedOffset.y;
        switch (g_PlayerOptionGame.shotType + g_PlayerOptionGame.character * 2) {
        case 0: {
            const PlayerOptionFloatPosition *p = &optionPositionData->unfocused[starts[count - 1] + i];
            options[i].unfocusedOffset.x = (int)(p->x * 128.0);
            options[i].unfocusedOffset.y = (int)(p->y * 128.0);
            p = &optionPositionData->focused[starts[count - 1] + i];
            options[i].focusedOffset.x = (int)(p->x * 128.0);
            focusedY = (int)(p->y * 128.0);
            const PlayerOptionFixedPosition *offset = focused != 0 ? &options[i].focusedOffset : &options[i].unfocusedOffset;
            const int &originY = position.y;
            PlayerOptionFixedPosition current = {position.x, offset->y};
            current.x += offset->x;
            current.y += originY;
            PublishMainOptionPositions(options[i].position, options[i].previousPosition, current);
            AnmId id = resource->CreateVm(NULL, 11, 12, 0);
            options[i].primaryVm = id;
            break;
        }
        case 1: {
            const PlayerOptionFloatPosition *p = &optionPositionData->unfocused[starts[count - 1] + i];
            options[i].unfocusedOffset.x = (int)(p->x * 128.0);
            options[i].unfocusedOffset.y = (int)(p->y * 128.0);
            p = &optionPositionData->focused[starts[count - 1] + i];
            options[i].focusedOffset.x = (int)(p->x * 128.0);
            focusedY = (int)(p->y * 128.0);
            const PlayerOptionFixedPosition *offset = focused != 0 ? &options[i].focusedOffset : &options[i].unfocusedOffset;
            const int &originY = position.y;
            PlayerOptionFixedPosition current = {position.x, offset->y};
            current.x += offset->x;
            current.y += originY;
            PublishMainOptionPositions(options[i].position, options[i].previousPosition, current);
            AnmId id = resource->CreateVm(NULL, 12, 12, 0);
            options[i].primaryVm = id;
            break;
        }
        case 2: {
            const PlayerOptionFloatPosition *p = &optionPositionData->unfocused[starts[count - 1] + i];
            options[i].unfocusedOffset.x = (int)(p->x * 128.0);
            options[i].unfocusedOffset.y = (int)(p->y * 128.0);
            p = &optionPositionData->focused[starts[count - 1] + i];
            options[i].focusedOffset.x = (int)(p->x * 128.0);
            focusedY = (int)(p->y * 128.0);
            const PlayerOptionFixedPosition *offset = focused != 0 ? &options[i].focusedOffset : &options[i].unfocusedOffset;
            PlayerOptionFixedPosition current = *offset;
            current.x += position.x;
            current.y += position.y;
            PublishMainOptionPositions(options[i].position, options[i].previousPosition, current);
            AnmId id = resource->CreateVm(NULL, 11, 12, 0);
            options[i].primaryVm = id;
            break;
        }
        case 3: {
            const PlayerOptionFloatPosition *p = &optionPositionData->unfocused[starts[count - 1] + i];
            options[i].unfocusedOffset.x = (int)(p->x * 128.0);
            options[i].unfocusedOffset.y = (int)(p->y * 128.0);
            p = &optionPositionData->focused[starts[count - 1] + i];
            options[i].focusedOffset.x = (int)(p->x * 128.0);
            focusedY = (int)(p->y * 128.0);
            const PlayerOptionFixedPosition *offset = focused != 0 ? &options[i].focusedOffset : &options[i].unfocusedOffset;
            const int &dy = offset->y;
            const PlayerOptionFixedPosition current = {position.x + offset->x, dy + position.y};
            PublishMainOptionPositions(options[i].position, options[i].previousPosition, current);
            AnmId id = resource->CreateVm(NULL, 12, 12, 0);
            options[i].primaryVm = id;
            break;
        }
        case 4: {
            const PlayerOptionFloatPosition *p = &optionPositionData->unfocused[starts[count - 1] + i];
            options[i].unfocusedOffset.x = (int)(p->x * 128.0);
            options[i].unfocusedOffset.y = (int)(p->y * 128.0);
            p = &optionPositionData->focused[starts[count - 1] + i];
            options[i].focusedOffset.x = (int)(p->x * 128.0);
            focusedY = (int)(p->y * 128.0);
            const PlayerOptionFixedPosition *offset = focused != 0 ? &options[i].focusedOffset : &options[i].unfocusedOffset;
            const int &dy = offset->y;
            const PlayerOptionFixedPosition current = {position.x + offset->x, dy + position.y};
            PublishMainOptionPositions(options[i].position, options[i].previousPosition, current);
            AnmId id = resource->CreateVm(NULL, 15, 12, 0);
            options[i].primaryVm = id;
            break;
        }
        case 5: {
            const PlayerOptionFloatPosition *p = &optionPositionData->unfocused[starts[count - 1] + i];
            options[i].unfocusedOffset.x = (int)(p->x * 128.0);
            options[i].unfocusedOffset.y = (int)(p->y * 128.0);
            p = &optionPositionData->focused[starts[count - 1] + i];
            options[i].focusedOffset.x = (int)(p->x * 128.0);
            focusedY = (int)(p->y * 128.0);
            const PlayerOptionFixedPosition *offset = focused != 0 ? &options[i].focusedOffset : &options[i].unfocusedOffset;
            const int &dy = offset->y;
            const PlayerOptionFixedPosition current = {position.x + offset->x, dy + position.y};
            PublishMainOptionPositions(options[i].position, options[i].previousPosition, current);
            AnmId id = resource->CreateVm(NULL, 16, 12, 0);
            options[i].primaryVm = id;
            break;
        }
        }
        options[i].state = 2;
    }
    for (; i < 8; ++i) {
        options[i].state = 0;
        StopOptionVm(options[i].primaryVm);
    }
    previousOptionCount = count;
    for (int j = 0; j < 8; ++j)
        options[j].needsReset = 1;
}

} // namespace th128
