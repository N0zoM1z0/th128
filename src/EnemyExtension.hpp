#pragma once
#include "EnemyFrame.hpp"

namespace th128 {
// Target-backed physical views. The original class names and TU are unknown.
struct EnemyShooterPosition {
    float x, y, z;
    void SetPolar(float angle, float distance);
};

struct EnemyShooterCommand {
    float r, s, a, b;                      // +0x00..+0x0F
    int operand[4];                       // +0x10..+0x1F
    unsigned int type;                    // +0x20
    int asyncFlag;                        // +0x24
    const char *text;                     // +0x28, opcode 0x21A
};

struct EnemyShooter {
    unsigned int type, color;             // +0x00, +0x04
    EnemyShooterPosition position;        // +0x08..+0x13
    float angle1, angle2;                 // +0x14, +0x18
    float speed1, speed2;                 // +0x1C, +0x20
    float distance;                       // +0x24
    EnemyShooterCommand commands[18];    // +0x28..+0x33F
    float laserValue340;                  // Set by 0x258; meaning provisional
    unsigned char unknown344[0x0C];
    int laserValues350[5];                // 0x259, +0x350..+0x360
    short ways, layers;                   // +0x364, +0x366
    unsigned short aimMode;               // +0x368
    short unknown36A;
    unsigned int flags36C;                // Bit 0x20 enables volley SFX
    int sound;                            // +0x370
    int field374, field378, field37C;
};

typedef char EnemyShooterCommandSize[sizeof(EnemyShooterCommand) == 0x2C ? 1 : -1];
typedef char EnemyShooterSize[sizeof(EnemyShooter) == 0x380 ? 1 : -1];
typedef char EnemyShooterExOffset[offsetof(EnemyShooter, commands) == 0x28 ? 1 : -1];
typedef char EnemyShooterCountOffset[offsetof(EnemyShooter, ways) == 0x364 ? 1 : -1];
typedef char EnemyShooterSoundOffset[offsetof(EnemyShooter, sound) == 0x370 ? 1 : -1];

// Four 0x0042A400 creation packets. Field names that depend on the laser
// constructors remain provisional; each command offset is directly observed.
struct EnemyLaserLinePacket {
    EnemyShooterPosition start;
    float angle, shooterY, shooterX, shooterZ, value340, speed;
    unsigned int type, color;
    float distance;
    unsigned int flags;
    EnemyShooterCommand commands[18];
    int sound, field374;
};
struct EnemyLaserInfinitePacket {
    EnemyShooterPosition start;
    float unknown0C[3];
    float angle, unknown1C, shooterY, shooterX, value340, speed;
    int parameter350[4];
    int sound, field374, id;
    float distance;
    unsigned int type, color, flags;
    EnemyShooterCommand commands[18];
    EnemyLaserInfinitePacket();
};
struct EnemyLaserCurvePacket {
    EnemyShooterPosition start;
    float angle, value340, speed;
    unsigned int type, color;             // +0x18 / +0x1C, independent VM selectors
    int curveParameter;                   // +0x20
    float distance;
    unsigned int flags;
    EnemyShooterCommand commands[18];
    int sound, field374, unknown34C;
    float initialTime;                    // +0x350, for a borrowed path
};
struct EnemyLaserSpecialPacket {
    EnemyShooterPosition start;
    float unknown0C[3];
    float angle, unknown1C, shooterZ, value340;
    int id;
    unsigned int color;
    float distance;
    int parameter350, unknown38;
    EnemyShooterCommand commands[18];
};
typedef char EnemyLaserLineSize[sizeof(EnemyLaserLinePacket) == 0x354 ? 1 : -1];
typedef char EnemyLaserInfiniteSize[sizeof(EnemyLaserInfinitePacket) == 0x374 ? 1 : -1];
typedef char EnemyLaserCurveSize[sizeof(EnemyLaserCurvePacket) == 0x354 ? 1 : -1];
typedef char EnemyLaserSpecialSize[sizeof(EnemyLaserSpecialPacket) == 0x354 ? 1 : -1];
typedef char EnemyLaserLineEx[offsetof(EnemyLaserLinePacket, commands) == 0x34 ? 1 : -1];
typedef char EnemyLaserInfiniteEx[offsetof(EnemyLaserInfinitePacket, commands) == 0x5C ? 1 : -1];
typedef char EnemyLaserCurveParameterOffset[offsetof(EnemyLaserCurvePacket, curveParameter) == 0x20 ? 1 : -1];
typedef char EnemyLaserCurveEx[offsetof(EnemyLaserCurvePacket, commands) == 0x2C ? 1 : -1];
typedef char EnemyLaserSpecialEx[offsetof(EnemyLaserSpecialPacket, commands) == 0x3C ? 1 : -1];

struct EnemyExtensionActor;
struct EnemyExtensionData {
    CoreMotionState previous, current, relative, absolute;
    float hitbox[4];                                   // +0D0
    AnmId animations[16];                              // +0E0
    CoreFloat3 animationOffsets[16];                   // +120
    int animationParents[14];                          // +1E0
    unsigned char unknown218[8];
    int animationResourceIndex, boundAnimationResource, boundAnimationScript;
    int directionScript, direction, scriptGroup, layer;
    int spawnDefaults[12];                             // +23C
    ZunTimer age, age2;
    unsigned char unknown294[0x0C];
    AnmVmVectorTransition relativePosition, absolutePosition;
    EmInterp2D relativePolar, absolutePolar, relativeOrbit, absoluteOrbit;
    EmInterp2D relativeEllipse, absoluteEllipse;       // +428 / +464
    EnemyShooter shooters[16];                         // +4A0
    EnemyShooterPosition shooterOffsets[16];           // +3CA0
    EnemyShooterPosition shooterOrigins[16];           // +3D60
    float width, height;
    float boundsCenterX, boundsCenterY, boundsWidth, boundsHeight;
    unsigned char unknown3E38[4];
    EclHp hp;
    DropArea drops;                                    // +3E54
    unsigned char unknown3E88[4];
    int deathScript, deathResource, flashTicks, unknown3E98, hitSound;
    ZunTimer damageProtection, collisionProtection;
    unsigned char unknown3EC8[0x1C];
    union {
        unsigned int flags;
        struct {
            unsigned int : 20;
            unsigned int mirrorMotion : 1;
            unsigned int : 3;
            unsigned int registeredBoss : 1;
            unsigned int : 3;
            unsigned int flag28 : 1;
            unsigned int flag29 : 1;
            unsigned int : 2;
        } motionBits;
    };
    union {
        unsigned int flags2;
        struct {
            unsigned int flag0 : 1;
            unsigned int : 31;
        } extraBits;
    };
    int field3EEC, field3EF0, bossSlot;
    float pointBlankRadiusSquared;
    unsigned char unknown3EFC[0x80];
    EclRunVm *vm;
    EnemyFrameMesh *mesh;
    float meshRadiusGoal, meshRadius;
    unsigned int meshColor;
    float meshPhaseX, meshPhaseY;
    const char *deathSub;
    int field3F9C;
    EnemyAfterScript afterScript;
    int afterScriptMode;
    int (__thiscall *damage)(EnemyExtensionData *);
    void (__thiscall *collision)(EnemyExtensionData *);

    int Dispatch();
    void ComposePosition();
};
struct EnemyExtensionActor : EclRunVm {
    void *afterDeath;
    int id, field11C4;
    EnemyExtensionData data;
    int OnSubHook();
};
typedef char EnemyExtensionSize[sizeof(EnemyExtensionData) == 0x3FB0 ? 1 : -1];
typedef char EnemyExtensionActorData[offsetof(EnemyExtensionActor, data) == 0x11C8 ? 1 : -1];
typedef char EnemyExtensionFrameVm[offsetof(EnemyExtensionData, vm) == 0x3F7C ? 1 : -1];
typedef char EnemyExtensionFrameFlags[offsetof(EnemyExtensionData, flags) == 0x3EE4 ? 1 : -1];
typedef char EnemyExtensionFrameDrops[offsetof(EnemyExtensionData, drops) == 0x3E54 ? 1 : -1];
typedef char EnemyExtensionFrameCallbacks[offsetof(EnemyExtensionData, afterScript) == 0x3FA0 ? 1 : -1];
typedef char EnemyExtensionFrameEllipse[offsetof(EnemyExtensionData, relativeEllipse) == 0x428 ? 1 : -1];
typedef char EnemyExtensionFrameShooters[offsetof(EnemyExtensionData, shooters) == 0x4A0 ? 1 : -1];
typedef char EnemyExtensionFrameShooterOffsets[offsetof(EnemyExtensionData, shooterOffsets) == 0x3CA0 ? 1 : -1];
typedef char EnemyExtensionFrameShooterOrigins[offsetof(EnemyExtensionData, shooterOrigins) == 0x3D60 ? 1 : -1];

struct EnemyExtensionInterrupt {
    int hp, time;
    const char *hpSub, *timeSub;
};
inline EnemyExtensionActor *ExtensionActor(EclRunVm *vm)
{
    return static_cast<EnemyExtensionActor *>(vm);
}
inline EnemyExtensionInterrupt *ExtensionInterrupts(EclRunVm *vm)
{
    return reinterpret_cast<EnemyExtensionInterrupt *>(reinterpret_cast<unsigned char *>(vm) + 0x50C4);
}
} // namespace th128
