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

typedef char SceneScriptTimingLayout[
    offsetof(SceneFlashOwner, unknown020) == 0x20 && sizeof(SceneScriptTiming) == 0x18 &&
    offsetof(SceneScriptTiming, shakeTimer) == 4 ? 1 : -1];
typedef char SceneTransitionsLayout[
    offsetof(SceneFlashOwner, unknown04C) == 0x4C && offsetof(SceneTransitions, position) == 0x4C &&
    offsetof(SceneTransitions, up) == 0x98 && offsetof(SceneTransitions, fog) == 0xE4 &&
    sizeof(SceneTransitions) == 0x170 ? 1 : -1];
typedef char SceneFogLayout[
    offsetof(SceneCamera, unknown0FC) == 0xFC && sizeof(StageFog) == 0x1C ? 1 : -1];

inline void StartSceneTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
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
    SceneCommand *&current = *reinterpret_cast<SceneCommand **>(scene->unknown04C);
    SceneTransitions &transition = *reinterpret_cast<SceneTransitions *>(scene->unknown04C + 4);
    SceneScriptTiming &timing = *reinterpret_cast<SceneScriptTiming *>(scene->unknown020);
    StageFog &fog = *reinterpret_cast<StageFog *>(scene->camera.unknown0FC);
    SceneCamera &camera = scene->camera;
    ZunTimer &stageTimer = scene->stageTimer;

    if (current->time <= stageTimer.current) {
        do {
            const SceneCommand &command = *current;
            switch (command.opcode) {
            case 0:
                goto ApplyTransitions;
            case 1: {
                const int time = command.Operand<int>(4);
                stageTimer.Initialize();
                stageTimer.current = time;
                stageTimer.previous = time - 1;
                stageTimer.currentF = (float)time;
                current = reinterpret_cast<SceneCommand *>(scene->stageCommands + current->Operand<int>());
                continue;
            }
            case 2:
                camera.extraOffset = camera.pos;
                camera.pos = command.Operand<Zc2Vec3>();
                camera.extraOffset = Zc2Vec3(camera.pos.x - camera.extraOffset.x,
                                             camera.pos.y - camera.extraOffset.y,
                                             camera.pos.z - camera.extraOffset.z);
                break;
            case 3:
                transition.position.duration = command.Operand<int>();
                transition.position.mode = command.Operand<int>(4);
                CopyVector(transition.position.values, camera.pos);
                ReadVector(command, 8, transition.position.values + 3);
            ResetPositionTimer:
                StartSceneTimer(transition.position.timer);
                break;
            case 4:
                camera.at = command.Operand<Zc2Vec3>();
                break;
            case 5:
                transition.at.duration = command.Operand<int>();
                transition.at.mode = command.Operand<int>(4);
                CopyVector(transition.at.values, camera.at);
                ReadVector(command, 8, transition.at.values + 3);
            ResetAtTimer:
                StartSceneTimer(transition.at.timer);
                break;
            case 6:
                camera.up = command.Operand<Zc2Vec3>();
                break;
            case 18:
                transition.up.duration = command.Operand<int>();
                transition.up.mode = command.Operand<int>(4);
                CopyVector(transition.up.values, camera.up);
                ReadVector(command, 8, transition.up.values + 3);
                StartSceneTimer(transition.up.timer);
                break;
            case 7:
                camera.fovOrFar = command.Operand<float>();
                break;
            case 8: {
                memcpy(&fog.cr, &command.Operand<DWORD>(), sizeof(DWORD));
                fog.r = (float)fog.cr;
                fog.g = (float)fog.cg;
                fog.b = (float)fog.cb;
                fog.a = (float)fog.ca;
                fog.f0 = command.Operand<float>(4);
                fog.f1 = command.Operand<float>(8);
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
                transition.fog.duration = command.Operand<int>();
                transition.fog.start = fog;
                transition.fog.mode = command.Operand<int>(4);
                transition.fog.end = end;
                StartSceneTimer(transition.fog.timer);
                break;
            }
            case 10:
                transition.position.duration = command.Operand<int>();
                CopyVector(transition.position.values, camera.pos);
                ReadVector(command, 8, transition.position.values + 6);
                ReadVector(command, 20, transition.position.values + 3);
                ReadVector(command, 32, transition.position.values + 9);
                transition.position.mode = 8;
                goto ResetPositionTimer;
            case 11:
                transition.at.duration = command.Operand<int>();
                CopyVector(transition.at.values, camera.at);
                ReadVector(command, 8, transition.at.values + 6);
                ReadVector(command, 20, transition.at.values + 3);
                ReadVector(command, 32, transition.at.values + 9);
                transition.at.mode = 8;
                goto ResetAtTimer;
            case 12:
                timing.shakeMode = command.Operand<unsigned char>();
                if (timing.shakeMode == 0)
                    camera.offset = Zc2Vec3(0.0f, 0.0f, 0.0f);
                StartSceneTimer(timing.shakeTimer);
                break;
            case 13:
                g_LfcClearColor = command.Operand<DWORD>();
                break;
            case 14: {
                const int script = command.Operand<int>(4);
                AnmVm &vm = scene->worldVms[command.Operand<int>()].vm;
                if (script < 0) {
                    vm.flags &= ~1u;
                } else {
                    AnmResource *resource = scene->stageResource;
                    vm.ResetForReuse();
                    // Two consecutive font dimensions at +0x4D0.
                    vm.unknown4CC[4] = 16;
                    vm.unknown4CC[5] = 16;
                    resource->BindVmScript(&vm, script);
                }
                break;
            }
            case 17: {
                StageBgMini *oldMesh = scene->background;
                if (oldMesh != NULL) {
                    oldMesh->Cleanup();
                    delete oldMesh;
                }
                scene->minimumRadius = 112.0f;
                scene->background = NULL;
                scene->currentRadius = 192.0f;
                scene->unknown3824 = -1;
                scene->phase.x = scene->phase.y = NormalizeAngle(0.0f);
                scene->distortionMode = current->Operand<int>();
                if (scene->minimumRadius > 0.0f) {
                    if (scene->distortionMode == 1)
                        scene->background = reinterpret_cast<StageBgMini *>(new SceneScriptMesh(17, 7));
                    else
                        scene->background = reinterpret_cast<StageBgMini *>(new SceneScriptMesh(17, 17));
                }
                break;
            }
            }
            current = current->Next();
        } while (current->time <= stageTimer.current);
    }
    stageTimer.Increment();

ApplyTransitions:
    float result[3];
    if (transition.at.duration != 0)
        camera.at = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&transition.at, result));
    if (transition.position.duration != 0)
        camera.pos = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&transition.position, result));
    if (transition.fog.duration != 0)
        fog = transition.fog.Step();
    if (transition.up.duration != 0)
        camera.up = *reinterpret_cast<Zc2Vec3 *>(InterpolateVector(&transition.up, result));

    const double pi = 3.14159265358979323846f;
    if (timing.shakeMode == 0)
        return 0;
    switch (timing.shakeMode) {
    case 1: {
        float angle = (float)(timing.shakeTimer.currentF * pi * 2.0 / 512.0);
        angle = NormalizeAngle(angle);
        const float wave = cosf(angle);
        camera.offset.x = (float)(-50.0 * (wave - 1.0));
        camera.up.x = (float)((wave - 1.0) * -0.1f);
        goto AdvanceShortShake;
    }
    case 2: {
        float angle = (float)(timing.shakeTimer.currentF * pi * 2.0 / 2048.0);
        angle = NormalizeAngle(angle);
        const float wave = sinf(angle);
        camera.offset.x = (float)(wave * 50.0);
        camera.offset.z = (float)(sinf(NormalizeAngle(angle + angle)) * 50.0);
        camera.up.x = (float)(-wave * (double)0.05f);
        timing.shakeTimer.Increment();
        if (timing.shakeTimer.current >= 2048)
            SetUpdateTimerCurrent(&timing.shakeTimer, 0);
        break;
    }
    case 5: {
        const float angle = (float)(timing.shakeTimer.currentF * pi * 2.0 / 2048.0 - pi);
        camera.offset.x = (float)(sinf(angle) * 20.0);
        timing.shakeTimer.Increment();
        if (timing.shakeTimer.current >= 2048)
            SetUpdateTimerCurrent(&timing.shakeTimer, 0);
        break;
    }
    case 6: {
        const float angle = (float)(timing.shakeTimer.currentF * pi * 2.0 / 512.0 - pi);
        camera.offset.x = (float)(sinf(angle) * -15.0);
        timing.shakeTimer.Increment();
        if (timing.shakeTimer.current >= 1024)
            SetUpdateTimerCurrent(&timing.shakeTimer, 0);
        break;
    }
    case 7: {
        const float angle = (float)(timing.shakeTimer.currentF * pi * 2.0 / 512.0 - pi);
        const float wave = sinf(angle);
        camera.offset.x = (float)(-15.0 * wave);
        camera.up.x = (float)(-wave * (double)0.01f);
        goto AdvanceShortShake;
    }
    }
    return 0;

AdvanceShortShake:
    timing.shakeTimer.Increment();
    if (timing.shakeTimer.current >= 512)
        SetUpdateTimerCurrent(&timing.shakeTimer, 0);
    return 0;
}
}
