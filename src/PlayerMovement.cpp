#include "PlayerMovement.hpp"
#include "PlayerStageReset.hpp"
#include "CardActivityViews.hpp"

#include <string.h>

namespace th128 {

extern const PlayerOptionFixedPosition g_PlayerMoveDirections[9] = {
    {0, 0}, {0, -1}, {0, 1}, {-1, 0}, {1, 0}, {-1, -1}, {1, -1}, {-1, 1}, {1, 1}
};

namespace {
struct PlayerInputMotionState {
    int previousX, previousY, directionIndex;
};
static_assert(offsetof(PlayerUpdateState, unknownF64) == 0xF64 &&
    offsetof(PlayerInputMotionState, directionIndex) == 8, "player input motion view");

struct PlayerMovementInputView {
    PlayerMovementData motion;
    unsigned char betweenMotionAndInput[0xF64 - 0xEE0 - sizeof(PlayerMovementData)];
    PlayerInputMotionState input;
};
static_assert(offsetof(PlayerMovementInputView, input) == 0xF64 - 0xEE0,
    "movement and input offsets in the player");

inline PlayerInputMotionState &PlayerInputMotion(PlayerUpdateState &player) {
    return *reinterpret_cast<PlayerInputMotionState *>(player.unknownF64);
}

inline AnmVm *FindMovingOptionVm(AnmId id) {
    if (id.id != 0) {
        AnmManager *manager = g_AnmManager;
        for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
        for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
    }
    return 0;
}

typedef int (__fastcall *PlayerOptionMotionCallback)(PlayerOption *);
inline PlayerOptionMotionCallback MotionCallback(const PlayerOption &option) {
    return *reinterpret_cast<PlayerOptionMotionCallback const *>(option.unknown0D8 + 4);
}
}

static __forceinline void MoveFocusEffect(AnmId &effectId, const ZunVec3 &position) {
    AnmManager *manager = g_AnmManager;
    if (manager->GetVmById(effectId) == 0) {
        effectId.id = 0;
    } else {
        const ZunVec3 point = {(float)(position.x + 128.0 + 192.0), (float)(position.y + 16.0), position.z};
        const AnmId liveId = effectId;
        AnmVm *effect = manager->GetVmById(liveId);
        if (effect != 0)
            effect->position = point;
    }
}

static __forceinline void ResetOptionPosition(int &needsReset, PlayerOptionFixedPosition &current,
    const PlayerOptionFixedPosition &target)
{
    needsReset = 0;
    current.x = target.x;
    current.y = target.y;
}

struct OptionTranslation {
    int x, y;

    __forceinline OptionTranslation(const PlayerOptionFixedPosition &origin, const PlayerOptionFixedPosition &offset)
        : x(origin.x), y(origin.y)
    {
        x += offset.x;
        y += offset.y;
    }
};

static __forceinline void PublishOptionPosition(PlayerOptionFixedPosition &position, const OptionTranslation &destination)
{
    position.x = destination.x;
    position.y = destination.y;
}

struct OptionBlendNumerators {
    int x, y;

    __forceinline OptionBlendNumerators(int &targetX, const PlayerOptionFixedPosition &target,
        const PlayerOptionFixedPosition &current, int blend)
        : x(target.x), y(target.y)
    {
        targetX = x;
        y -= current.y;
        x -= current.x;
        y *= blend;
        x *= blend;
    }
};

static __forceinline void AdvanceOptionCoordinate(int &position, const int &step)
{
    position += step;
}

static __forceinline bool CollapseMovingOption(PlayerOption &option, const PlayerOptionFixedPosition &position,
    const unsigned int &frames)
{
    option.position = position;
    if ((int)frames < 30)
        return false;
    option.state = 0;
    return true;
}

static __forceinline void SmoothOptionPosition(PlayerOptionFixedPosition &current, const PlayerOptionFixedPosition &target, int blend) {
    if (blend >= 30) {
        // The snap uses the unweighted X sampled while forming the two dividends.
        int targetX;
        const OptionBlendNumerators weighted(targetX, target, current, blend);
        const int x = weighted.x / 100;
        const int y = weighted.y / 100;
        if (x != 0 || y != 0) {
            current.x += x;
            AdvanceOptionCoordinate(current.y, y);
        } else {
            current.x = targetX;
            current.y = target.y;
        }
    }
}

int PlayerUpdateState::MoveFromInput() {
    unsigned int buttons = g_PlayerUpdateButtons;
    int &directionIndex = *reinterpret_cast<int *>(unknownF64 + 8);
    if ((buttons & 0x50) == 0x50)
        directionIndex = 5;
    else if ((buttons & 0x60) == 0x60)
        directionIndex = 7;
    else if ((buttons & 0x90) == 0x90)
        directionIndex = 6;
    else if ((buttons & 0xA0) == 0xA0)
        directionIndex = 8;
    else if (buttons & 0x20)
        directionIndex = 2;
    else if (buttons & 0x10)
        directionIndex = 1;
    else if (buttons & 0x40)
        directionIndex = 3;
    else if ((signed char)buttons < 0)
        directionIndex = 4;
    else
        PlayerInputMotion(*this).directionIndex = 0;

    int &focused = reinterpret_cast<PlayerStageResetState *>(this)->focused;
    int &blend = PlayerOptionBlendPercent(*this);
    if (g_PlayerUpdateStage != 0 && g_PlayerUpdateStage->running && aliveTimer.current >= 4) {
        const unsigned char focusButtons = *reinterpret_cast<const unsigned char *>(&g_PlayerUpdateButtons);
        focused = (focusButtons & 8) != 0 || cooldown.current >= 12;
    } else {
        focused = 0;
        blend = 30;
    }

    const unsigned int offset = static_cast<unsigned int>(directionIndex) * sizeof(PlayerOptionFixedPosition);
    const unsigned char *const table = reinterpret_cast<const unsigned char *>(g_PlayerMoveDirections);
    PlayerOptionFixedPosition axis;
    memcpy(&axis, table + offset, sizeof(axis));
    PlayerMovementData &motion = PlayerMovement(*this);
    int vx, vy;
    if (focused) {
        if (effectId.id == 0) {
            const AnmId created = g_CardEffectResources->resource->CreateVmByScript(0x50, 0, 12, 0);
            effectId = created;
        }
        vx = (directionIndex >= 5 ? motion.focusedDiagonalSpeed : motion.focusedSpeed) * axis.x;
        vy = (directionIndex >= 5 ? motion.focusedDiagonalSpeed : motion.focusedSpeed) * axis.y;
    } else {
        if (g_AnmManager->GetVmById(effectId) != 0)
            g_AnmManager->StopVmById(effectId, 1);
        effectId.id = 0;
        vx = (directionIndex >= 5 ? motion.diagonalSpeed : motion.straightSpeed) * axis.x;
        vy = (directionIndex >= 5 ? motion.diagonalSpeed : motion.straightSpeed) * axis.y;
    }
    vx = (int)(vx * speed);
    vy = (int)(vy * speed);
    int &previousX = PlayerInputMotion(*this).previousX;
    int rightScript;
    if (vx < 0 && previousX >= 0) {
        resource->BindVmScript(&vms[0], 1);
        goto startRight;
    }
    if (vx == 0) {
        if (previousX < 0)
            resource->BindVmScript(&vms[0], 2);
        goto releaseRight;
    }
startRight:
    if (vx > 0 && previousX <= 0) {
        rightScript = 3;
        goto bindRight;
    }
    if (vx != 0)
        goto commitMotion;
releaseRight:
    if (previousX <= 0)
        goto commitMotion;
    rightScript = 4;
bindRight:
    resource->BindVmScript(&vms[0], rightScript);
commitMotion:
    PlayerMovementInputView &views = *reinterpret_cast<PlayerMovementInputView *>(unknownEE0);
    views.input.previousX = vx;
    views.input.previousY = vy;

    views.motion.delta.x = (float)vx * g_TimeScale;
    views.motion.delta.y = (float)vy * g_TimeScale;
    if (views.input.directionIndex != 0)
        views.motion.direction = views.motion.delta;
    motion.step.x = (int)motion.delta.x;
    const int stepY = (int)motion.delta.y;
    fixedPosition.x += motion.step.x;
    const int positionX = fixedPosition.x;
    fixedPosition.y += stepY;
    motion.step.y = stepY;
    const int positionY = fixedPosition.y;
    if (positionX < -184 * 128)
        fixedPosition.x = -184 * 128;
    else if (positionX > 184 * 128)
        fixedPosition.x = 184 * 128;
    if (positionY < 32 * 128)
        fixedPosition.y = 32 * 128;
    else if (positionY > 432 * 128)
        fixedPosition.y = 432 * 128;

    const double pixel = 0.0078125;
    position.x = (float)(fixedPosition.x * pixel);
    position.y = (float)(fixedPosition.y * pixel);
    MoveFocusEffect(effectId, position);

    unsigned int &collapseFrames = unknown438F0[0];
    if ((flags & 0x10) != 0)
        ++collapseFrames;
    for (int i = 0; i < 8; ++i) {
        PlayerOption &option = options[i];
        if (option.state == 0)
            continue;
        if ((flags & 0x10) == 0) {
            const PlayerOptionFixedPosition &offset = focused ? option.focusedOffset : option.unfocusedOffset;
            const OptionTranslation destination(fixedPosition, offset);
            PublishOptionPosition(option.position, destination);
            PlayerOptionMotionCallback callback = MotionCallback(option);
            if (callback != 0)
                callback(&option);
        } else {
            if (CollapseMovingOption(option, fixedPosition, collapseFrames)) {
                const AnmId &id = option.primaryVm;
                g_AnmManager->StopVmById(id, 1);
                g_AnmManager->StopVmById(option.indicatorVm, 1);
                previousOptionCount = 0;
                continue;
            }
        }
        if (!option.needsReset) {
            SmoothOptionPosition(option.previousPosition, option.position, blend);
        } else {
            ResetOptionPosition(option.needsReset, option.previousPosition, option.position);
        }

        const ZunVec3 xy = {(float)(option.previousPosition.x * pixel),
            (float)(option.previousPosition.y * pixel), 0.0f};
        AnmVm *primary = FindMovingOptionVm(option.primaryVm);
        if (primary != 0) {
            primary->position.x = (float)(128.0 + xy.x + 192.0);
            primary->position.y = (float)(xy.y + 16.0);
            primary->position.z = xy.z;
        }
        AnmVm *indicator = FindMovingOptionVm(option.indicatorVm);
        if (indicator != 0) {
            indicator->position.x = (float)(xy.x + 128.0 + 192.0);
            indicator->position.y = (float)(xy.y + 16.0);
            indicator->position.z = xy.z;
        }
    }
    return 0;
}

} // namespace th128
