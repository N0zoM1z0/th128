#pragma once
#include "AnmManager.hpp"
#include "PlayerOptions.hpp"
#include "ZunMath.hpp"
namespace th128 {
// Partial JP v1.00a player/shot views for definition-table callbacks.
// Slot addresses 0x004B1CDC..0x004B1CEC establish the callback family.
// Option primaryVm is at player +0x8780 + index*0xE4; field names are
// reconstruction hypotheses, while offsets and the fastcall/RET 4 ABI
// are target observations.
struct ShotSoundPlayer {
    unsigned char unknown000[0xECC]; float x;
    unsigned char unknownED0[0x86D0 - 0xED0];
    PlayerOption options[10];
};
struct ShotSoundDefinition { unsigned char unknown00[0x1C]; signed char optionIndex; };
struct ShotSoundShot {
    unsigned char unknown00[0x2C]; ZunVec3 velocity;
    unsigned char unknown38[0x54 - 0x38]; void *trackedTarget;
    unsigned char unknown58[0x0C]; unsigned int trackedTargetId;
    unsigned char unknown68[4]; float height;
    unsigned char unknown70[4]; ShotSoundDefinition *definition;
};
struct ShotSoundPosition;
extern ShotSoundPlayer *g_ShotSoundPlayer;
int __fastcall ClearShotHeightAndPlayHit(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
int __fastcall ClearShotTrackedTargetA(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
int __fastcall ClearShotTrackedTargetB(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
int __fastcall ShotCallbackNoOp(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
int __fastcall SetShotVelocityYFromOptionVm(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
typedef int (__fastcall *ShotSoundCallback)(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
}
