#pragma once
namespace th128 {
// Partial physical views for JP v1.00a callback 0x004401E0. The definition
// at 0x004B1CB0 uses +0x30 as its on-hit slot. Player ECX and position stack
// arguments belong to that callback interface even though this body ignores them.
struct ShotSoundPlayer { unsigned char unknown000[0xECC]; float x; };
struct ShotSoundShot { unsigned char unknown00[0x6C]; float height; };
struct ShotSoundPosition;
extern ShotSoundPlayer *g_ShotSoundPlayer;
int __fastcall ClearShotHeightAndPlayHit(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
typedef int (__fastcall *ShotSoundCallback)(ShotSoundPlayer *, ShotSoundShot *, const ShotSoundPosition *);
}
