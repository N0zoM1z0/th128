#include "SceneFlash.hpp"
#include "SceneMeshConstruction.hpp"
#include "AnmResource.hpp"
#include "AsciiInfCore.hpp"
#include "StageFogStep.hpp"
#include "AngleMath.hpp"
#include "UpdateTimer.hpp"
#include <math.h>
#include <new>
#include <string.h>

float *InterpolateVector(AnmVmVectorTransition *transition, float result[3]);

namespace th128 {
extern DWORD g_LfcClearColor;

namespace {
struct SceneCommand {
    int time;
    short opcode;
    short size;

    template <typename T> const T &Operand(int offset = 0) const {
        return *reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + sizeof(*this) + offset);
    }

    SceneCommand *Next() {
        return reinterpret_cast<SceneCommand *>(reinterpret_cast<char *>(this) + size);
    }
};

typedef char SceneCommandSize[(sizeof(SceneCommand) == 8) ? 1 : -1];

struct SceneScriptTiming {
    unsigned char shakeMode;
    ZunTimer shakeTimer;
};

struct SceneTransitions {
    AnmVmVectorTransition at, position, up;
    StageFogStep fog;
};

// Keep the script fields relative to the same scene base as the camera.
struct SceneScriptStateView {
    unsigned char prefix[0x20];
    SceneScriptTiming motion;
    ZunTimer timer;
    SceneCommand *current;
    SceneTransitions transition;
};

typedef char SceneScriptStateLayout[
    offsetof(SceneScriptStateView, motion) == offsetof(SceneFlashOwner, unknown020) &&
    offsetof(SceneScriptStateView, timer) == offsetof(SceneFlashOwner, stageTimer) &&
    offsetof(SceneScriptStateView, current) == offsetof(SceneFlashOwner, unknown04C) &&
    offsetof(SceneScriptStateView, transition) == 0x50 ? 1 : -1];

typedef char SceneScriptTimingLayout[
    offsetof(SceneFlashOwner, unknown020) == 0x20 && sizeof(SceneScriptTiming) == 0x18 &&
    offsetof(SceneScriptTiming, shakeTimer) == 4 ? 1 : -1];
typedef char SceneTransitionsLayout[
    offsetof(SceneFlashOwner, unknown04C) == 0x4C && offsetof(SceneTransitions, position) == 0x4C &&
    offsetof(SceneTransitions, up) == 0x98 && offsetof(SceneTransitions, fog) == 0xE4 &&
    sizeof(SceneTransitions) == 0x170 ? 1 : -1];
typedef char SceneFogLayout[
    offsetof(SceneCamera, unknown0FC) == 0xFC && sizeof(StageFog) == 0x1C ? 1 : -1];

inline int TimerFrame(const ZunTimer &timer) { return timer.current; }

inline SceneScriptStateView &State(SceneFlashOwner *scene) {
    return *reinterpret_cast<SceneScriptStateView *>(scene);
}

inline StageFog &CameraFog(SceneCamera &camera) {
    return *reinterpret_cast<StageFog *>(camera.unknown0FC);
}

inline void StartSceneTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}

inline void SetSceneTimer(ZunTimer &timer, int value) {
    timer.Initialize();
    timer.current = value;
    timer.previous = value - 1;
    timer.currentF = (float)value;
}

inline void StartTransitionTimer(ZunTimer &timer) {
    if (!timer.initialized) {
        timer.current = 0;
        timer.previous = -999999;
        timer.currentF = 0.0f;
        timer.gameSpeed = &g_TimeScale;
        timer.initialized = 1;
    }
    timer.current = 0;
    timer.currentF = 0.0f;
    timer.previous = -1;
}

inline Zc2Vec3 Difference(const Zc2Vec3 &a, const Zc2Vec3 &b) {
    return Zc2Vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline void PublishCameraVector(const SceneCommand &command, Zc2Vec3 &destination) {
    destination.x = command.Operand<float>();
    destination.y = command.Operand<float>(4);
    destination.z = command.Operand<float>(8);
}

inline Zc2Vec3 SampleCommandVector(const SceneCommand &command, int offset) {
    return Zc2Vec3(command.Operand<float>(offset), command.Operand<float>(offset + 4),
                   command.Operand<float>(offset + 8));
}

// The background distortion is one object at +0x3818 of the scene.
struct SceneDistortion {
    StageBgMini *mesh;
    float minimumRadius, currentRadius;
    unsigned int unknown00C;
    ScenePhase phase;
    int mode;
};

typedef char SceneDistortionLayout[
    offsetof(SceneDistortion, minimumRadius) + offsetof(SceneFlashOwner, background) ==
        offsetof(SceneFlashOwner, minimumRadius) &&
    offsetof(SceneDistortion, mode) + offsetof(SceneFlashOwner, background) ==
        offsetof(SceneFlashOwner, distortionMode) ? 1 : -1];

inline void SetPhase(ScenePhase *phase, float angle) {
    phase->x = angle;
    phase->y = angle;
}
}

__declspec(noinline) int __stdcall ExecuteSceneScript(SceneFlashOwner *scene) {
    while (State(scene).current->time <= TimerFrame(State(scene).timer)) {
        const SceneCommand &command = *State(scene).current;
        switch (command.opcode) {
        case 0:
            goto ApplyTransitions;
        case 1: {
            const int time = command.Operand<int>(4);
            SetSceneTimer(State(scene).timer, time);
            State(scene).current = reinterpret_cast<SceneCommand *>(State(scene).current->Operand<int>() + scene->stageCommands);
            continue;
        }
        case 2:
            scene->camera.extraOffset = scene->camera.pos;
            scene->camera.pos.x = command.Operand<float>();
            scene->camera.pos.y = command.Operand<float>(4);
            scene->camera.pos.z = command.Operand<float>(8);
            scene->camera.extraOffset = Difference(scene->camera.pos, scene->camera.extraOffset);
            break;
        case 3: {
            const Zc2Vec3 end = SampleCommandVector(command, 8);
            State(scene).transition.position.duration = command.Operand<int>();
            State(scene).transition.position.mode = command.Operand<int>(4);
            memcpy(State(scene).transition.position.values, &scene->camera.pos, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.position.values + 3, &end, sizeof(Zc2Vec3));
            StartTransitionTimer(State(scene).transition.position.timer);
            break;
        }
        case 4:
            PublishCameraVector(command, scene->camera.at);
            break;
        case 5: {
            const Zc2Vec3 end = SampleCommandVector(command, 8);
            State(scene).transition.at.duration = command.Operand<int>();
            State(scene).transition.at.mode = command.Operand<int>(4);
            memcpy(State(scene).transition.at.values, &scene->camera.at, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.at.values + 3, &end, sizeof(Zc2Vec3));
            StartTransitionTimer(State(scene).transition.at.timer);
            break;
        }
        case 6:
            PublishCameraVector(command, scene->camera.up);
            break;
        case 18: {
            const Zc2Vec3 end = SampleCommandVector(command, 8);
            State(scene).transition.up.duration = command.Operand<int>();
            State(scene).transition.up.mode = command.Operand<int>(4);
            memcpy(State(scene).transition.up.values, &scene->camera.up, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.up.values + 3, &end, sizeof(Zc2Vec3));
            StartTransitionTimer(State(scene).transition.up.timer);
            break;
        }
        case 7:
            scene->camera.fovOrFar = command.Operand<float>();
            break;
        case 8: {
            memcpy(&CameraFog(scene->camera).cr, &command.Operand<DWORD>(), sizeof(DWORD));
            CameraFog(scene->camera).r = (float)CameraFog(scene->camera).cr;
            CameraFog(scene->camera).g = (float)CameraFog(scene->camera).cg;
            CameraFog(scene->camera).b = (float)CameraFog(scene->camera).cb;
            CameraFog(scene->camera).a = (float)CameraFog(scene->camera).ca;
            CameraFog(scene->camera).f0 = command.Operand<float>(4);
            CameraFog(scene->camera).f1 = command.Operand<float>(8);
            break;
        }
        case 9: {
            StageFog end;
            end.f0 = command.Operand<float>(12);
            end.f1 = command.Operand<float>(16);
            end.r = (float)command.Operand<unsigned char>(8);
            end.g = (float)command.Operand<unsigned char>(9);
            end.b = (float)command.Operand<unsigned char>(10);
            end.a = (float)command.Operand<unsigned char>(11);
            end.PackRgba();
            State(scene).transition.fog.duration = command.Operand<int>();
            State(scene).transition.fog.mode = command.Operand<int>(4);
            State(scene).transition.fog.start = CameraFog(scene->camera);
            State(scene).transition.fog.end = end;
            StartSceneTimer(State(scene).transition.fog.timer);
            break;
        }
        case 10: {
            const Zc2Vec3 first = SampleCommandVector(command, 8);
            const Zc2Vec3 end = SampleCommandVector(command, 20);
            const Zc2Vec3 last = SampleCommandVector(command, 32);
            State(scene).transition.position.duration = command.Operand<int>();
            memcpy(State(scene).transition.position.values, &scene->camera.pos, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.position.values + 6, &first, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.position.values + 3, &end, sizeof(Zc2Vec3));
            State(scene).transition.position.mode = 8;
            memcpy(State(scene).transition.position.values + 9, &last, sizeof(Zc2Vec3));
            StartTransitionTimer(State(scene).transition.position.timer);
            break;
        }
        case 11: {
            const Zc2Vec3 first = SampleCommandVector(command, 8);
            const Zc2Vec3 end = SampleCommandVector(command, 20);
            const Zc2Vec3 last = SampleCommandVector(command, 32);
            State(scene).transition.at.duration = command.Operand<int>();
            memcpy(State(scene).transition.at.values, &scene->camera.at, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.at.values + 6, &first, sizeof(Zc2Vec3));
            memcpy(State(scene).transition.at.values + 3, &end, sizeof(Zc2Vec3));
            State(scene).transition.at.mode = 8;
            memcpy(State(scene).transition.at.values + 9, &last, sizeof(Zc2Vec3));
            StartTransitionTimer(State(scene).transition.at.timer);
            break;
        }
        case 12:
            State(scene).motion.shakeMode = command.Operand<unsigned char>();
            if (State(scene).motion.shakeMode == 0) {
                scene->camera.offset.x = 0.0f;
                scene->camera.offset.y = 0.0f;
                scene->camera.offset.z = 0.0f;
            }
            StartSceneTimer(State(scene).motion.shakeTimer);
            break;
        case 13:
            g_LfcClearColor = command.Operand<DWORD>();
            break;
        case 14: {
            const int scriptIndex = command.Operand<int>(4);
            if (scriptIndex >= 0) {
                AnmVm &vm = scene->worldVms[command.Operand<int>()].vm;
                AnmResource *resource = scene->stageResource;
                vm.ResetForReuse();
                // Two consecutive font dimensions at +0x4D0.
                vm.unknown4CC[4] = 16;
                vm.unknown4CC[5] = 16;
                resource->BindVmScript(&vm, scriptIndex);
            } else {
                AnmVm *vm = &scene->worldVms[command.Operand<int>()].vm;
                vm->flags &= ~1u;
            }
            break;
        }
        case 17: {
            StageBgMini *oldMesh = scene->background;
            if (oldMesh != NULL) {
                oldMesh->Cleanup();
                delete oldMesh;
            }
            SceneDistortion *const distortion = reinterpret_cast<SceneDistortion *>(&scene->background);
            distortion->minimumRadius = 112.0f;
            distortion->mesh = NULL;
            distortion->currentRadius = 192.0f;
            distortion->unknown00C = -1;
            SetPhase(&distortion->phase, NormalizeAngle(0.0f));
            distortion->mode = State(scene).current->Operand<int>();
            if (distortion->minimumRadius > 0.0f) {
                if (distortion->mode == 1)
                    distortion->mesh = reinterpret_cast<StageBgMini *>(new SceneScriptMesh(17, 7));
                else
                    distortion->mesh = reinterpret_cast<StageBgMini *>(new SceneScriptMesh(17, 17));
            }
            break;
        }
        }
        State(scene).current = State(scene).current->Next();
    }
    State(scene).timer.Increment();

ApplyTransitions:
    if (State(scene).transition.at.duration != 0) {
        Zc2Vec3 result;
        scene->camera.at = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&State(scene).transition.at, &result.x));
    }
    if (State(scene).transition.position.duration != 0) {
        Zc2Vec3 result;
        scene->camera.pos = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&State(scene).transition.position, &result.x));
    }
    if (State(scene).transition.fog.duration != 0)
        CameraFog(scene->camera) = State(scene).transition.fog.Step();
    if (State(scene).transition.up.duration != 0) {
        Zc2Vec3 result;
        scene->camera.up = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&State(scene).transition.up, &result.x));
    }

    const double pi = 3.14159265358979323846f;
    if (State(scene).motion.shakeMode == 0)
        return 0;
    switch (State(scene).motion.shakeMode) {
    case 1: {
        float angle = (float)(State(scene).motion.shakeTimer.currentF * pi * 2.0 / 512.0);
        angle = NormalizeAngle(angle);
        scene->camera.offset.x = (float)(-50.0 * (cosf(angle) - 1.0));
        scene->camera.up.x = (float)((cosf(angle) - 1.0) * -0.1f);
        goto AdvanceShortShake;
    }
    case 2: {
        float angle = (float)(State(scene).motion.shakeTimer.currentF * pi * 2.0 / 2048.0);
        angle = NormalizeAngle(angle);
        scene->camera.offset.x = (float)(sinf(angle) * 50.0);
        scene->camera.offset.z = (float)(sinf(NormalizeAngle(angle + angle)) * 50.0);
        scene->camera.up.x = (float)(-sinf(angle) * (double)0.05f);
        State(scene).motion.shakeTimer.Increment();
        if (State(scene).motion.shakeTimer.current >= 2048)
            SetUpdateTimerCurrent(&State(scene).motion.shakeTimer, 0);
        break;
    }
    case 5: {
        const float angle = (float)(State(scene).motion.shakeTimer.currentF * pi * 2.0 / 2048.0 - pi);
        scene->camera.offset.x = (float)(sinf(angle) * 20.0);
        State(scene).motion.shakeTimer.Increment();
        if (State(scene).motion.shakeTimer.current >= 2048)
            SetUpdateTimerCurrent(&State(scene).motion.shakeTimer, 0);
        break;
    }
    case 6: {
        const float angle = (float)(State(scene).motion.shakeTimer.currentF * pi * 2.0 / 512.0 - pi);
        scene->camera.offset.x = (float)(sinf(angle) * -15.0);
        State(scene).motion.shakeTimer.Increment();
        if (State(scene).motion.shakeTimer.current >= 1024)
            SetUpdateTimerCurrent(&State(scene).motion.shakeTimer, 0);
        break;
    }
    case 7: {
        const float angle = (float)(State(scene).motion.shakeTimer.currentF * pi * 2.0 / 512.0 - pi);
        scene->camera.offset.x = (float)(-15.0 * sinf(angle));
        scene->camera.up.x = (float)(-sinf(angle) * (double)0.01f);
        goto AdvanceShortShake;
    }
    }
    return 0;

AdvanceShortShake:
    State(scene).motion.shakeTimer.Increment();
    if (State(scene).motion.shakeTimer.current >= 512)
        SetUpdateTimerCurrent(&State(scene).motion.shakeTimer, 0);
    return 0;
}
}
