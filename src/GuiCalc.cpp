#include "AnmResource.hpp"
#include "CardInf.hpp"
#include "EndingMeshHelpers.hpp"
#include "EnemyDropHelpers.hpp"
#include "EnemyFrame.hpp"
#include "GameThreadHelpers.hpp"
#include "GuiDialogConstruction.hpp"
#include "GuiDialogHelpers.hpp"
#include "GuiDialogTick.hpp"
#include "OpusWave04.hpp"
#include "OpusWave10.hpp"
#include "AngleMath.hpp"
#include "ReplayInitBatch.hpp"
#include "SoundManager.hpp"
#include <math.h>
#include <string.h>

using namespace th128;

extern "C" const double kTwoPi;

namespace {
struct HealthMarker {
    float fraction;
    int unknown04;
};

struct HealthRing {
    float shown;
    float target;
    int health;
    int unknown0C;
    HealthMarker markers[4];
    AnmId ids[7];
    int initialized;
    int nearPlayer;
};
typedef char HealthRingSize[sizeof(HealthRing) == 0x54 ? 1 : -1];

// This view preserves the verified GUI member offsets. The storage at
// +0x5908 is three health rings, distinct from the ANM resource at +0x5904.
struct GuiCalcState {
    unsigned char unknown00[0x10];
    AnmVm worldVms[8];
    AnmVm uiVms[8];
    AnmVm countdownVm;
    AnmVm bossIndicatorVm;
    unsigned char unknown5860[0x58D4 - 0x5860];
    AnmId captureVm;
    int showCapture;
    unsigned char unknown58DC[4];
    ZunTimer timer;
    unsigned char unknown58F4[0x5908 - 0x58F4];
    HealthRing rings[3];
    unsigned int flags;
    ZunTimer transitionTimer;
    GuiDialogObject *dialog;
    void *dialogTable;
    int countdown;
    int countdownFraction;
    int lastCountdown;
    int unknown5A30;
    AnmResource *resource;
    int routeScore;
    int resultFrames;
};
typedef char GuiCalcTailOffsets[(offsetof(GuiCalcState, rings) == 0x5908 &&
    offsetof(GuiCalcState, flags) == 0x5A04 && offsetof(GuiCalcState, dialog) == 0x5A1C &&
    offsetof(GuiCalcState, resource) == 0x5A34 && sizeof(GuiCalcState) == 0x5A40) ? 1 : -1];

struct EnemyHealth {
    int current;
    int maximum;
};

struct GuiCalcEnemy {
    unsigned char unknown00[0x11FC];
    ZunVec3 position;
    unsigned char unknown1208[0x5004 - 0x1208];
    EnemyHealth health;
    int displayHealth;
    unsigned char unknown5010[0x506C - 0x5010];
    int timerCurrent;
    unsigned char unknown5070[0x50AC - 0x5070];
    unsigned int flags;
};

inline GuiCalcEnemy *Boss(DropEnemyMgr *manager, int slot) {
    return reinterpret_cast<GuiCalcEnemy *>(manager->arr5C[slot]);
}

__forceinline void AdvanceEmbeddedTimer(ZunTimer &timer) {
    int current = timer.current;
    float *speed = timer.gameSpeed;
    timer.previous = current;
    if (*speed > (double)0.99f && *speed < 1.01f) {
        timer.current = timer.previous + 1;
        timer.currentF = (float)(timer.currentF + 1.0);
    } else {
        const double currentSpeed = *speed;
        float next = (float)(currentSpeed + timer.currentF);
        timer.currentF = next;
        timer.current = (int)next;
    }
}

__forceinline AnmVm *FindVm(AnmManager *manager, AnmId id) {
    if (id.id != 0) {
        for (AnmVmListNode *node = manager->worldVms; node != NULL; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
        for (AnmVmListNode *node = manager->uiVms; node != NULL; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
    }
    return NULL;
}

__forceinline AnmVm *FindListVm(AnmVmListNode *node, AnmId id) {
    for (; node != NULL; node = node->next) {
        AnmVm *vm = node->vm;
        if (vm->id == id.id)
            return vm;
    }
    return NULL;
}

__forceinline AnmVm *FindCurrentVm(AnmId id) {
    if (id.id == 0)
        return NULL;
    AnmVm *vm = FindListVm(g_AnmManager->worldVms, id);
    return vm != NULL ? vm : FindListVm(g_AnmManager->uiVms, id);
}

__forceinline AnmVm *ResolveVm(AnmManager *manager, AnmId &id) {
    AnmVm *vm = FindVm(manager, id);
    if (vm == NULL)
        id.id = 0;
    return vm;
}

__forceinline void MarkVmForRelease(AnmVm *vm) {
    if (vm != NULL) {
        vm->flags |= 0x20000000u;
        if (vm->childNode.previous == NULL) {
            for (AnmVmListNode *node = vm->childNode.next; node != NULL; node = node->next)
                node->vm->flags |= 0x20000000u;
        }
    }
}

__forceinline void ReleaseVm(AnmManager *manager, AnmId &id) {
    MarkVmForRelease(FindVm(manager, id));
    id.id = 0;
}

__forceinline void InterruptVm(AnmVm &vm, short value) {
    if (vm.stopCallback != NULL)
        vm.stopCallback(&vm, value);
    vm.currentFrame = value;
}

__forceinline void InterruptTree(AnmManager *manager, AnmId id, short value) {
    AnmVm *vm = FindVm(manager, id);
    if (vm != NULL) {
        InterruptVm(*vm, value);
        if (vm->childNode.previous == NULL) {
            for (AnmVmListNode *node = vm->childNode.next; node != NULL; node = node->next)
                InterruptVm(*node->vm, value);
        }
    }
}

__forceinline void ReleaseCurrentVm(AnmId &id) {
    AnmVm *vm = NULL;
    if (id.id != 0) {
        vm = FindListVm(g_AnmManager->worldVms, id);
        if (vm == NULL) {
            // The UI fallback has its own list-head sample after the world walk.
            AnmVmListNode *head;
            memcpy(&head, &g_AnmManager->uiVms, sizeof(head));
            vm = FindListVm(head, id);
        }
    }
    MarkVmForRelease(vm);
    id.id = 0;
}

__forceinline void ReleaseRing(GuiCalcState &gui, int slot) {
    if (gui.rings[slot].initialized) {
        for (int i = 0; i < 7; ++i)
            ReleaseCurrentVm(gui.rings[slot].ids[i]);
        gui.rings[slot].initialized = 0;
    }
}

__forceinline void MoveIndicator(GuiCalcState &gui, short frame, unsigned int state) {
    if (gui.bossIndicatorVm.stopCallback != NULL)
        gui.bossIndicatorVm.stopCallback(&gui.bossIndicatorVm, frame);
    gui.bossIndicatorVm.currentFrame = frame;
    gui.flags = (gui.flags & ~6u) | state;
}

const double kPi = (double)3.1415927f;
}

int __stdcall GdGuiCalc(GdGuiObj *object) {
    GuiCalcState &gui = *reinterpret_cast<GuiCalcState *>(object);
    if (gui.flags & 0x100u)
        gui.transitionTimer.Increment();
    if (gui.flags & 8u) {
        if (++gui.resultFrames == 180) {
            Ow10ScreenEffect *effect = new Ow10ScreenEffect;
            if (effect != NULL) {
                memset(effect, 0, sizeof(*effect));
                effect->flags |= 2u;
                struct FlashRegistration {
                    ChainCallback calc;
                    ChainCallback draw;
                    int calcPriority;
                    int drawPriority;
                };
                const FlashRegistration registration = {Ow10FlashCalc, Ow10FadeDrawB, 15, 75};
                effect->calcElem = g_Chain->CreateAndRegisterCalcImmediate(
                    registration.calc, effect, registration.calcPriority);
                effect->drawElem = g_Chain->CreateAndRegisterDrawImmediate(
                    registration.draw, effect, registration.drawPriority);
                effect->calcElem->onDeletion = Ow10EffectDeleted;
                effect->timer.Initialize();
                effect->timer.current = 0;
                effect->timer.currentF = 0.0f;
                effect->timer.previous = -1;
                effect->type = 5;
                effect->duration = 200;
                effect->param20 = 0;
                effect->param24 = 0;
                effect->param28 = 0;
            }
        }
        if (gui.resultFrames >= 380) {
            if (g_GtGameThread->isReplay)
                Ow4EndReplayPlayback();
            else if (g_RibGameState.stageNum < 23)
                g_EndNextScene = (g_EndSupFlags & 0x2000u) ? 2 : 15;
            else
                g_EndNextScene = (g_EndSupFlags & 0x2000u) ? 2 : 16;
        }
    }
    if (gui.showCapture && g_AnmManager->GetVmById(gui.captureVm) == NULL) {
        gui.captureVm.id = 0;
        gui.showCapture = 0;
    }
    for (int i = 0; i < 8; ++i)
        gui.worldVms[i].Update();
    for (int i = 0; i < 8; ++i)
        gui.uiVms[i].Update();
    gui.countdownVm.Update();

    if (g_DropEnemyMgr != NULL) {
        if (gui.countdown >= 0 && (Boss(g_DropEnemyMgr, 0) != NULL || Boss(g_DropEnemyMgr, 1) != NULL) &&
            !(g_DropEnemyMgr->flags7C & 1u) && gui.dialog == NULL) {
            if (gui.countdown < gui.lastCountdown) {
                if (gui.countdown < 5) {
                    InterruptVm(gui.countdownVm, 9);
                    g_SoundManager.PlaySfx(12);
                } else if (gui.countdown < 10) {
                    InterruptVm(gui.countdownVm, 8);
                    g_SoundManager.PlaySfx(11);
                }
            } else if (gui.countdown > gui.lastCountdown) {
                InterruptVm(gui.countdownVm, 7);
            }
            gui.lastCountdown = gui.countdown;
        }
        if (g_DropEnemyMgr != NULL && !(g_DropEnemyMgr->flags7C & 1u)) {
            for (int i = 0; i < 3; ++i) {
                GuiCalcEnemy *enemy = Boss(g_DropEnemyMgr, i);
                if (enemy == NULL) {
                    gui.rings[i].shown = 0.0f;
                    gui.rings[i].markers[0].fraction = 0.0f;
                    gui.rings[i].markers[1].fraction = 0.0f;
                    gui.rings[i].markers[2].fraction = 0.0f;
                    gui.rings[i].markers[3].fraction = 0.0f;
                    ReleaseRing(gui, i);
                    continue;
                }
                if (enemy->health.current >= 100000 || (enemy->flags & 0x11u) || enemy->timerCurrent > 0 || gui.dialog != NULL) {
                    if (gui.rings[i].initialized) {
                        AnmId *part = gui.rings[i].ids;
                        int remaining = sizeof(gui.rings[i].ids) / sizeof(gui.rings[i].ids[0]);
                        for (; remaining != 0; --remaining, ++part) {
                            ReleaseCurrentVm(*part);
                        }
                        gui.rings[i].initialized = 0;
                    }
                    continue;
                }

                // Keep the live health pair separate from the eligibility check above.
                const EnemyHealth &health = enemy->health;
                gui.rings[i].health = health.current;
                float &target = gui.rings[i].target;
                target = (float)gui.rings[i].health / (float)health.maximum;
                if (gui.rings[i].shown < gui.rings[i].target)
                    gui.rings[i].shown = (float)(gui.rings[i].shown + (double)0.025f);
                if (gui.rings[i].shown > gui.rings[i].target)
                    gui.rings[i].shown = gui.rings[i].target;
                if (!gui.rings[i].initialized) {
                    AnmId fillId = gui.resource->CreateVmByScript(0xA2, NULL, 23, 0);
                    gui.rings[i].ids[0] = fillId;
                    AnmId innerId = gui.resource->CreateVmByScript(0xA3, NULL, 23, 0);
                    gui.rings[i].ids[1] = innerId;
                    AnmId outerId = gui.resource->CreateVmByScript(0xA4, NULL, 23, 0);
                    gui.rings[i].ids[2] = outerId;
                    AnmId marker0 = gui.resource->CreateVmByScript(0xA5, NULL, 23, 0);
                    gui.rings[i].ids[3] = marker0;
                    AnmId marker1 = gui.resource->CreateVmByScript(0xA5, NULL, 23, 0);
                    gui.rings[i].ids[4] = marker1;
                    AnmId marker2 = gui.resource->CreateVmByScript(0xA5, NULL, 23, 0);
                    gui.rings[i].ids[5] = marker2;
                    AnmId marker3 = gui.resource->CreateVmByScript(0xA5, NULL, 23, 0);
                    gui.rings[i].ids[6] = marker3;
                    gui.rings[i].initialized = 1;
                }

                // A failed lookup clears its ID, but does not skip the
                // position update. This pass expects the ring parts to live.
                AnmId &fillHandle = gui.rings[i].ids[0];
                AnmVm *fill;
                if (fillHandle.id == 0)
                    fill = NULL;
                else
                    fill = FindCurrentVm(fillHandle);
                if (fill == NULL)
                    fillHandle.id = 0;
                fill->unknown024 = (float)(-gui.rings[i].shown * kTwoPi);
                fill->flags |= 4u;
                ZunVec3 center;
                center.x = (float)(enemy->position.x + 128.0 + 192.0);
                center.y = (float)(enemy->position.y + 16.0);
                center.z = enemy->position.z;
                fill->position = center;
                AnmId &innerHandle = gui.rings[i].ids[1];
                AnmVm *inner;
                if (innerHandle.id == 0)
                    inner = NULL;
                else
                    inner = FindVm(g_AnmManager, innerHandle);
                if (inner == NULL)
                    innerHandle.id = 0;
                inner->position = center;
                AnmVm *outer = ResolveVm(g_AnmManager, gui.rings[i].ids[2]);
                // The marker walk keeps its manager sample until the visible arm refreshes it.
                AnmManager *markerManager = g_AnmManager;
                outer->position = center;

                HealthRing &ring = gui.rings[i];
                // Preserve the accumulated Z between successive visible markers.
                ZunVec3 offset;
                offset.z = 0.0f;
                for (int j = 0; j < 4; ++j) {
                    AnmId &id = ring.ids[j + 3];
                    AnmVm *marker;
                    if (id.id == 0)
                        marker = NULL;
                    else
                        marker = FindVm(markerManager, id);
                    if (marker == NULL)
                        id.id = 0;
                    const HealthMarker &point = ring.markers[j];
                    if (point.fraction == 0.0f || point.fraction >= ring.shown) {
                        marker->flags &= ~2u;
                    } else {
                        marker->flags |= 2u;
                        const unsigned int flags = marker->flags;
                        float angle = NormalizeAngle((float)(-kPi - point.fraction * kTwoPi));
                        marker->flags = flags | 4u;
                        marker->unknown02C = angle;
                        float sine = sinf(angle);
                        float cosine = cosf(angle);
                        markerManager = g_AnmManager;
                        offset.y = (float)(cosine * 56.0 + sine * 0.0);
                        const float x = (float)(cosine * 0.0 - 56.0 * sine);
                        offset.x = x + center.x;
                        offset.y += center.y;
                        offset.z = center.z + offset.z;
                        marker->position = offset;
                    }
                }

                // Each hysteresis arm reads the current positions and rounds
                // only the final squared distance.
                if (ring.nearPlayer) {
                    enemy = Boss(g_DropEnemyMgr, i);
                    const double dy = (double)enemy->position.y - g_EnemyFramePlayer->position.y;
                    const double dx = (double)enemy->position.x - g_EnemyFramePlayer->position.x;
                    const float distance = (float)(dy * dy + dx * dx);
                    if (distance >= 9216.0f) {
                        for (int j = 0; j < 7; ++j)
                            InterruptTree(g_AnmManager, ring.ids[j], 2);
                        ring.nearPlayer = 0;
                    }
                } else {
                    enemy = Boss(g_DropEnemyMgr, i);
                    const double dy = (double)enemy->position.y - g_EnemyFramePlayer->position.y;
                    const double dx = (double)enemy->position.x - g_EnemyFramePlayer->position.x;
                    const float distance = (float)(dy * dy + dx * dx);
                    if (distance < 6400.0) {
                        for (int j = 0; j < 7; ++j)
                            InterruptTree(g_AnmManager, ring.ids[j], 3);
                        ring.nearPlayer = 1;
                    }
                }
            }
        }
    }

    GuiDialogObject *dialog = gui.dialog;
    if (dialog != NULL) {
        if (reinterpret_cast<GuiDialogScriptState *>(dialog)->ExecuteScript() == 0) {
            AdvanceEmbeddedTimer(dialog->timer004);
        } else {
            dialog = gui.dialog;
            if (dialog != NULL) {
                AnmManager *manager = g_AnmManager;
                ReleaseVm(manager, dialog->vmIds[0]);
                ReleaseVm(manager, dialog->vmIds[1]);
                ReleaseVm(manager, dialog->vmIds[2]);
                ReleaseVm(manager, dialog->vmIds[3]);
                ReleaseVm(manager, dialog->vmIds[4]);
                ReleaseVm(manager, dialog->vmIds[5]);
                ReleaseVm(manager, dialog->vmIds[6]);
                ReleaseVm(manager, dialog->vmIds[7]);
                ReleaseVm(manager, dialog->vmIds[8]);
                ReleaseVm(manager, dialog->vmIds[9]);
                ::operator delete(dialog);
            }
            gui.dialog = NULL;
        }
    }

    DropEnemyMgr *manager = g_DropEnemyMgr;
    if (manager != NULL) {
        GuiCalcEnemy *enemy = Boss(manager, 0);
        if (enemy != NULL && (~(enemy->flags >> 5) & 1u) && (~enemy->flags & 1u)) {
            bool reset = false;
            if (g_CardInf->flags & 1u) {
                unsigned int state = (gui.flags >> 1) & 3u;
                if (state == 0 && enemy->displayHealth < 2000)
                    MoveIndicator(gui, 7, 2);
                else if (state == 1 && enemy->displayHealth < 1000)
                    MoveIndicator(gui, 8, 4);
                else if (state == 2 && enemy->displayHealth < 400)
                    MoveIndicator(gui, 9, 6);
                else if (state == 3 && enemy->displayHealth > 400)
                    reset = true;
            } else {
                unsigned int state = (gui.flags >> 1) & 3u;
                if (state == 0 && enemy->displayHealth < 700)
                    MoveIndicator(gui, 7, 2);
                else if (state == 1 && enemy->displayHealth < 400)
                    MoveIndicator(gui, 8, 4);
                else if (state == 2 && enemy->displayHealth < 200)
                    MoveIndicator(gui, 9, 6);
                else if (state == 3 && enemy->displayHealth > 200)
                    reset = true;
            }
            // The two threshold tables share the return to state zero.
            if (reset)
                MoveIndicator(gui, 10, 0);
            gui.bossIndicatorVm.Update();
            gui.bossIndicatorVm.position.x = (float)(enemy->position.x + 32.0 + 192.0);
            gui.bossIndicatorVm.position.y = 480.0f;
            float distance = enemy->position.x - g_EnemyFramePlayer->position.x;
            distance = fabsf(distance);
            unsigned char &alpha = reinterpret_cast<unsigned char *>(&gui.bossIndicatorVm.color)[3];
            if (distance >= 64.0f)
                alpha = 255;
            else
                alpha = (unsigned char)((int)(distance * 191.0 * (1.0 / 64.0)) + 64);
            if (enemy->position.x < -192.0f || enemy->position.x > 192.0f)
                alpha = 0;
        }
    }
    AdvanceEmbeddedTimer(gui.timer);
    return 1;
}

namespace th128 {
int __fastcall GuiCalcCallback(void *gui) {
    return GdGuiCalc(static_cast<GdGuiObj *>(gui));
}
}
