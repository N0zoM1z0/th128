#pragma once
#include "AnmManager.hpp"
#include "PlayerOptions.hpp"
#include "GameThreadHelpers.hpp"

// Partial JP target views; original class names and private callee contexts remain provisional.
namespace th128 {
struct PlayerUpdateVector : ZunVec3 {
    void SetPolar(float angle, float radius);
};
struct PlayerUpdateMotion {
    ZunVec3 position;
    PlayerUpdateVector velocity;
    float step, angle, radius, radialStep, axisAngle, factor;
    unsigned int flags;
    void Update();
};
struct PlayerUpdateVolume {
    float radius, radiusStep, secondaryRadius, secondaryStep;
    unsigned char unknown010[8];
    PlayerUpdateMotion motion;
    ZunTimer timer;
    int kind, counter, limit, mode, parameter;
    unsigned int flags;
};
struct PlayerUpdateDialog {
    unsigned char unknown000[0x6C];
    AnmId vmId;
};
struct PlayerUpdateGui {
    unsigned char unknown000[0x5A04];
    unsigned int flags;
    unsigned char unknown5A08[0x14];
    PlayerUpdateDialog *dialog;
};
struct PlayerUpdateStage {
    unsigned char unknown000[0x10];
    int deaths;
    unsigned int unknown014;
    int field018;
    unsigned char unknown01C[0xC0 - 0x1C];
    int running;
};
struct PlayerUpdateReplay {
    unsigned char unknown000[0x10];
    int mode;
};
struct PlayerUpdateState {
    unsigned int ownerFlags, unknown004;
    void *calcElement, *drawElement;
    PlayerOptionResource *resource;
    AnmVm vms[3];
    ZunVec3 position;
    PlayerOptionFixedPosition fixedPosition;
    unsigned char unknownEE0[0xF1C - 0xEE0];
    ZunVec3 primaryMin, primaryMax;
    ZunVec3 primaryExtent, secondaryExtent, tertiaryExtent;
    ZunVec3 respawnPosition;
    unsigned char unknownF64[0x0C];
    int horizontalState, verticalState, state;
    PlayerOptionPositionData *optionData;
    ZunTimer stateTimer, aliveTimer;
    unsigned char unknownFA8[0x87A8 - 0xFA8];
    AnmId effectId, indicatorId;
    float speed;
    PlayerOption options[8];
    int volumeGate;
    unsigned char volumeByte, unknown8ED9[3];
    PlayerUpdateVolume volumes[2000];
    unsigned char unknown4385C[0x438D8 - 0x4385C];
    ZunTimer protection;
    unsigned int flags;
    unsigned int unknown438F0[2];
    int previousOptionCount;
    ZunTimer chargeTimer, cooldown;
    unsigned char unknown43924[0x10];
    ZunVec3 halfSecondaryMin, halfSecondaryMax;
    ZunVec3 tertiaryMin, tertiaryMax;
    ZunVec3 secondaryMin, secondaryMax;

    void MoveFromInput();
    void HandleDeath();
};
typedef char PlayerUpdateVmOffset[(offsetof(PlayerUpdateState, vms) == 0x14) ? 1 : -1];
typedef char PlayerUpdatePositionOffset[(offsetof(PlayerUpdateState, position) == 0xECC) ? 1 : -1];
typedef char PlayerUpdateVolumeSize[(sizeof(PlayerUpdateVolume) == 0x78) ? 1 : -1];
typedef char PlayerUpdateVolumesOffset[(offsetof(PlayerUpdateState, volumes) == 0x8EDC) ? 1 : -1];
typedef char PlayerUpdateProtectionOffset[(offsetof(PlayerUpdateState, protection) == 0x438D8) ? 1 : -1];

extern PlayerUpdateGui *g_PlayerUpdateGui;
extern PlayerUpdateStage *g_PlayerUpdateStage;
extern PlayerUpdateReplay *g_PlayerUpdateReplay;
extern GtGlobalsObj g_PlayerUpdateGame;
extern unsigned int g_PlayerUpdateButtons;
void CancelPlayerBullets();
void BeginReplayFailure();
void BeginGameFailure();
void __stdcall AdjustPlayerBombGauge(int amount);
void __stdcall UpdatePlayerActiveSystem(PlayerUpdateState *player);
void __stdcall UpdatePlayerSharedSystem(PlayerUpdateState *player);
int __stdcall UpdatePlayerState(PlayerUpdateState *player);
int __fastcall PlayerUpdateCallback(void *player);
}
