#pragma once

#include "AnmManager.hpp"
#include "InterpBatch1.hpp"
#include "AnmVm.hpp"
#include "AnmVectorInterpolation.hpp"
#include "CoreMathHelpers.hpp"
#include "EclVmRun.hpp"
#include "EnemyEclHelpers.hpp"
#include "EnemyDropHelpers.hpp"
#include "SceneMesh.hpp"
#include "EnemyMgrMathHelpers.hpp"
#include "EnemyAfterScript.hpp"

namespace th128 {
// Embedded enemy data view, reached by adding 0x11C8 to the complete enemy.
// Names and original class identity remain provisional.
typedef SceneMesh EnemyFrameMesh;
struct EnemyFrameData {
    CoreMotionState previous, current, relative, absolute; // +000..+0CF
    float hitbox[4];                                      // +0D0
    AnmId animations[14];                                 // +0E0
    unsigned char unknown118[8];
    CoreFloat3 animationOffsets[14];                      // +120
    unsigned char unknown1C8[0x18];
    int animationParents[14];                             // +1E0
    unsigned char unknown218[0x14];
    int directionScript, direction, unknown234, layer;    // +22C
    unsigned char unknown23C[0x30];
    ZunTimer age, age2;                                   // +26C, +280
    unsigned char unknown294[0x0C];
    AnmVmVectorTransition relativePosition;               // +2A0
    AnmVmVectorTransition absolutePosition;               // +2EC
    EmInterp2D relativePolar;                             // +338
    EmInterp2D absolutePolar;                             // +374
    EmInterp2D relativeOrbit;                             // +3B0
    EmInterp2D absoluteOrbit;                             // +3EC
    unsigned char unknown428[0x3E20 - 0x428];
    float width, height;                                 // +3E20
    float boundsCenterX, boundsCenterY, boundsWidth, boundsHeight; // +3E28
    unsigned char unknown3E38[4];
    EclHp hp;                                            // +3E3C
    DropState drop;                                      // +3E54
    unsigned char unknown3E68[0x2C];
    int flashTicks, unknown3E98, hitSound;                 // +3E94
    ZunTimer damageProtection, collisionProtection;       // +3EA0, +3EB4
    unsigned char unknown3EC8[0x1C];
    unsigned int flags, flags2;                          // +3EE4, +3EE8
    unsigned char unknown3EEC[0x90];
    EclRunVm *vm;                                        // +3F7C
    EnemyFrameMesh *mesh;                                // +3F80
    float meshRadiusGoal, meshRadius;                    // +3F84, +3F88
    unsigned int meshColor;                              // +3F8C
    float meshPhaseX, meshPhaseY;                        // +3F90, +3F94
    unsigned char unknown3F98[8];
    EnemyAfterScript afterScript;                         // +3FA0
    void *unknown3FA4;
    int (__thiscall *damage)(EnemyFrameData *);            // +3FA8
    void (__thiscall *collision)(EnemyFrameData *);        // +3FAC

    int Update();                                       // 0x00416160
    void ComposePosition();                             // 0x00416030
};
typedef char EnemyFrameSize[(sizeof(EnemyFrameData) == 0x3FB0) ? 1 : -1];
typedef char EnemyFrameVmOffset[(offsetof(EnemyFrameData, vm) == 0x3F7C) ? 1 : -1];
typedef char EnemyFrameFlagsOffset[(offsetof(EnemyFrameData, flags) == 0x3EE4) ? 1 : -1];
typedef char EnemyFrameHpOffset[(offsetof(EnemyFrameData, hp) == 0x3E3C) ? 1 : -1];
typedef char EnemyFrameInterpOffset[(offsetof(EnemyFrameData, relativePolar) == 0x338) ? 1 : -1];

struct EnemyFrameManager {
    unsigned char unknown00[0x24];
    int damageFromSpecial, damageFromNormal;
};
// Partial layout from the JP collision/hit owners; allocation size is unresolved.
struct CollisionShape;
struct EnemyFramePlayer {
    unsigned char unknown000[0x10];
    AnmResource *resource;
    AnmVm animation;
    unsigned char unknown4FC[0xECC - 0x4FC];
    ZunVec3 position;
    unsigned char unknownED8[0xF1C - 0xED8];
    float collisionMinX, collisionMinY;
    unsigned char unknownF24[4];
    float collisionMaxX, collisionMaxY;
    unsigned char unknownF30[4];
    float extentX, extentY;
    unsigned char unknownF3C[0xF78 - 0xF3C];
    int state;
    CollisionShape *shape;
    ZunTimer hitTime;
    unsigned char unknownF94[0x438D8 - 0xF94];
    ZunTimer protectionTimer;
    unsigned int flags;
    int CollideRectangle(const CoreFloat3 *position, const IbVec2 *size);
    int CollideCircle(const CoreFloat3 *position, float radius);
    int CollideBox(const CoreFloat3 *position, float angle, float width, float length);
    int CollideCenteredBox(const CoreFloat3 *position, float angle, float width, float length);
    void ApplyCollisionHit();
};
typedef char EnemyPlayerPositionOffset[(offsetof(EnemyFramePlayer, position) == 0xECC) ? 1 : -1];
typedef char EnemyPlayerCollisionMinOffset[(offsetof(EnemyFramePlayer, collisionMinX) == 0xF1C) ? 1 : -1];
typedef char EnemyPlayerCollisionMaxOffset[(offsetof(EnemyFramePlayer, collisionMaxX) == 0xF28) ? 1 : -1];
typedef char EnemyPlayerExtentOffset[(offsetof(EnemyFramePlayer, extentX) == 0xF34) ? 1 : -1];
typedef char EnemyPlayerStateOffset[(offsetof(EnemyFramePlayer, state) == 0xF78) ? 1 : -1];
typedef char EnemyPlayerShapeOffset[(offsetof(EnemyFramePlayer, shape) == 0xF7C) ? 1 : -1];
typedef char EnemyPlayerHitTimeOffset[(offsetof(EnemyFramePlayer, hitTime) == 0xF80) ? 1 : -1];
typedef char EnemyPlayerProtectionOffset[(offsetof(EnemyFramePlayer, protectionTimer) == 0x438D8) ? 1 : -1];
typedef char EnemyPlayerFlagsOffset[(offsetof(EnemyFramePlayer, flags) == 0x438EC) ? 1 : -1];
struct EnemyFrameGui {
    unsigned char unknown00[0x5A1C];
    int active;
};
struct EnemyFrameSupervisor {
    unsigned char unknown00[0x60];
    unsigned int flags;
};
struct EnemyFrameSpell {
    unsigned char unknown00[0x7C];
    unsigned int flags;
};
extern EnemyFrameManager *g_EnemyFrameManager;
extern EnemyFramePlayer *g_EnemyFramePlayer;
extern EnemyFrameGui *g_EnemyFrameGui;
extern EnemyFrameSupervisor *g_EnemyFrameSupervisor;
extern EnemyFrameSpell *g_EnemyFrameSpell;
extern CoreFloat3 g_EnemyFrameStageOffset;

// Logical interfaces for target providers not yet joined to this model.
// Their private LTCG register contracts must be recovered in linked contexts.
EmVec2 *StepEnemyFramePair(EmInterp2D *interpolation, EmVec2 *result);
// Target 0x0043FBF0 reads three stack parameters and returns with RET 0xC.
int __stdcall CollectEnemyFrameDamage(const CoreFloat3 *current,
    const float *hitbox, int *special);
int FinishEnemyFrameDeath(EclRunVm *vm);
}
