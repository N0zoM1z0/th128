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

inline StageFog &CameraFog(SceneCamera &camera) {
    return *reinterpret_cast<StageFog *>(camera.unknown0FC);
}

inline void StartSceneTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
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

inline void ReadVector(const SceneCommand &command, int offset, float *out) {
    const Zc2Vec3 value = command.Operand<Zc2Vec3>(offset);
    out[0] = value.x;
    out[1] = value.y;
    out[2] = value.z;
}

inline void CopyVector(float *out, const Zc2Vec3 &value) {
    out[0] = value.x;
    out[1] = value.y;
    out[2] = value.z;
}
}

__declspec(noinline) int __stdcall ExecuteSceneScript(SceneFlashOwner *scene) {
    SceneScriptStateView &script = *reinterpret_cast<SceneScriptStateView *>(scene);
    SceneCamera &camera = scene->camera;

    if (script.current->time <= script.timer.current) {
        do {
            const SceneCommand &command = *script.current;
            switch (command.opcode) {
            case 0:
                goto ApplyTransitions;
            case 1: {
                const int time = command.Operand<int>(4);
                script.timer.Initialize();
                script.timer.current = time;
                script.timer.previous = time - 1;
                script.timer.currentF = (float)time;
                script.current = reinterpret_cast<SceneCommand *>(scene->stageCommands + script.current->Operand<int>());
                continue;
            }
            case 2:
                camera.extraOffset = camera.pos;
                PublishCameraVector(command, camera.pos);
                camera.extraOffset = Zc2Vec3(camera.pos.x - camera.extraOffset.x,
                                             camera.pos.y - camera.extraOffset.y,
                                             camera.pos.z - camera.extraOffset.z);
                break;
            case 3:
                script.transition.position.duration = command.Operand<int>();
                script.transition.position.mode = command.Operand<int>(4);
                CopyVector(script.transition.position.values, camera.pos);
                ReadVector(command, 8, script.transition.position.values + 3);
            ResetPositionTimer:
                StartSceneTimer(script.transition.position.timer);
                break;
            case 4:
                PublishCameraVector(command, camera.at);
                break;
            case 5:
                script.transition.at.duration = command.Operand<int>();
                script.transition.at.mode = command.Operand<int>(4);
                CopyVector(script.transition.at.values, camera.at);
                ReadVector(command, 8, script.transition.at.values + 3);
            ResetAtTimer:
                StartSceneTimer(script.transition.at.timer);
                break;
            case 6:
                PublishCameraVector(command, camera.up);
                break;
            case 18:
                script.transition.up.duration = command.Operand<int>();
                script.transition.up.mode = command.Operand<int>(4);
                CopyVector(script.transition.up.values, camera.up);
                ReadVector(command, 8, script.transition.up.values + 3);
                StartSceneTimer(script.transition.up.timer);
                break;
            case 7:
                camera.fovOrFar = command.Operand<float>();
                break;
            case 8: {
                memcpy(&CameraFog(camera).cr, &command.Operand<DWORD>(), sizeof(DWORD));
                CameraFog(camera).r = (float)CameraFog(camera).cr;
                CameraFog(camera).g = (float)CameraFog(camera).cg;
                CameraFog(camera).b = (float)CameraFog(camera).cb;
                CameraFog(camera).a = (float)CameraFog(camera).ca;
                CameraFog(camera).f0 = command.Operand<float>(4);
                CameraFog(camera).f1 = command.Operand<float>(8);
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
                script.transition.fog.duration = command.Operand<int>();
                script.transition.fog.start = CameraFog(camera);
                script.transition.fog.mode = command.Operand<int>(4);
                script.transition.fog.end = end;
                StartSceneTimer(script.transition.fog.timer);
                break;
            }
            case 10: {
                const Zc2Vec3 first = SampleCommandVector(command, 8);
                const Zc2Vec3 end = SampleCommandVector(command, 20);
                const Zc2Vec3 last = SampleCommandVector(command, 32);
                script.transition.position.duration = command.Operand<int>();
                memcpy(script.transition.position.values, &camera.pos, sizeof(camera.pos));
                memcpy(script.transition.position.values + 6, &first, sizeof(first));
                memcpy(script.transition.position.values + 3, &end, sizeof(end));
                memcpy(script.transition.position.values + 9, &last, sizeof(last));
                script.transition.position.mode = 8;
                goto ResetPositionTimer;
            }
            case 11: {
                const Zc2Vec3 first = SampleCommandVector(command, 8);
                const Zc2Vec3 end = SampleCommandVector(command, 20);
                const Zc2Vec3 last = SampleCommandVector(command, 32);
                script.transition.at.duration = command.Operand<int>();
                memcpy(script.transition.at.values, &camera.at, sizeof(camera.at));
                memcpy(script.transition.at.values + 6, &first, sizeof(first));
                memcpy(script.transition.at.values + 3, &end, sizeof(end));
                memcpy(script.transition.at.values + 9, &last, sizeof(last));
                script.transition.at.mode = 8;
                goto ResetAtTimer;
            }
            case 12:
                script.motion.shakeMode = command.Operand<unsigned char>();
                if (script.motion.shakeMode == 0)
                    camera.offset = Zc2Vec3(0.0f, 0.0f, 0.0f);
                StartSceneTimer(script.motion.shakeTimer);
                break;
            case 13:
                g_LfcClearColor = command.Operand<DWORD>();
                break;
            case 14: {
                const int scriptIndex = command.Operand<int>(4);
                AnmVm &vm = scene->worldVms[command.Operand<int>()].vm;
                if (scriptIndex < 0) {
                    vm.flags &= ~1u;
                } else {
                    AnmResource *resource = scene->stageResource;
                    vm.ResetForReuse();
                    // Two consecutive font dimensions at +0x4D0.
                    vm.unknown4CC[4] = 16;
                    vm.unknown4CC[5] = 16;
                    resource->BindVmScript(&vm, scriptIndex);
                }
                break;
            }
            case 17: {
                StageBgMini *oldMesh = scene->background;
                if (oldMesh != NULL) {
                    oldMesh->Cleanup();
                    delete oldMesh;
                }
                float &minimumRadius = scene->minimumRadius;
                minimumRadius = 112.0f;
                scene->background = NULL;
                scene->currentRadius = 192.0f;
                scene->unknown3824 = -1;
                const float angle = NormalizeAngle(0.0f);
                scene->phase.x = angle;
                scene->phase.y = angle;
                int &mode = scene->distortionMode;
                mode = script.current->Operand<int>();
                if (minimumRadius > 0.0f) {
                    if (mode == 1)
                        scene->background = reinterpret_cast<StageBgMini *>(new SceneScriptMesh(17, 7));
                    else
                        scene->background = reinterpret_cast<StageBgMini *>(new SceneScriptMesh(17, 17));
                }
                break;
            }
            }
            script.current = script.current->Next();
        } while (script.current->time <= script.timer.current);
    }
    script.timer.Increment();

ApplyTransitions:
    float result[3];
    if (script.transition.at.duration != 0)
        camera.at = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&script.transition.at, result));
    if (script.transition.position.duration != 0)
        camera.pos = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&script.transition.position, result));
    if (script.transition.fog.duration != 0)
        CameraFog(camera) = script.transition.fog.Step();
    if (script.transition.up.duration != 0)
        camera.up = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&script.transition.up, result));

    const double pi = 3.14159265358979323846f;
    if (script.motion.shakeMode == 0)
        return 0;
    switch (script.motion.shakeMode) {
    case 1: {
        float angle = (float)(script.motion.shakeTimer.currentF * pi * 2.0 / 512.0);
        angle = NormalizeAngle(angle);
        const float wave = cosf(angle);
        camera.offset.x = (float)(-50.0 * (wave - 1.0));
        camera.up.x = (float)((wave - 1.0) * -0.1f);
        goto AdvanceShortShake;
    }
    case 2: {
        float angle = (float)(script.motion.shakeTimer.currentF * pi * 2.0 / 2048.0);
        angle = NormalizeAngle(angle);
        const float wave = sinf(angle);
        camera.offset.x = (float)(wave * 50.0);
        camera.offset.z = (float)(sinf(NormalizeAngle(angle + angle)) * 50.0);
        camera.up.x = (float)(-wave * (double)0.05f);
        script.motion.shakeTimer.Increment();
        if (script.motion.shakeTimer.current >= 2048)
            SetUpdateTimerCurrent(&script.motion.shakeTimer, 0);
        break;
    }
    case 5: {
        const float angle = (float)(script.motion.shakeTimer.currentF * pi * 2.0 / 2048.0 - pi);
        camera.offset.x = (float)(sinf(angle) * 20.0);
        script.motion.shakeTimer.Increment();
        if (script.motion.shakeTimer.current >= 2048)
            SetUpdateTimerCurrent(&script.motion.shakeTimer, 0);
        break;
    }
    case 6: {
        const float angle = (float)(script.motion.shakeTimer.currentF * pi * 2.0 / 512.0 - pi);
        camera.offset.x = (float)(sinf(angle) * -15.0);
        script.motion.shakeTimer.Increment();
        if (script.motion.shakeTimer.current >= 1024)
            SetUpdateTimerCurrent(&script.motion.shakeTimer, 0);
        break;
    }
    case 7: {
        const float angle = (float)(script.motion.shakeTimer.currentF * pi * 2.0 / 512.0 - pi);
        const float wave = sinf(angle);
        camera.offset.x = (float)(-15.0 * wave);
        camera.up.x = (float)(-wave * (double)0.01f);
        goto AdvanceShortShake;
    }
    }
    return 0;

AdvanceShortShake:
    script.motion.shakeTimer.Increment();
    if (script.motion.shakeTimer.current >= 512)
        SetUpdateTimerCurrent(&script.motion.shakeTimer, 0);
    return 0;
}
}
