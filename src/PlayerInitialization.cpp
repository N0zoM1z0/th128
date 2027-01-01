#include "EhBatchA.hpp"
#include "EhBatchF.hpp"
#include "CleanBatchB.hpp"
#include "Chain.hpp"
#include "GameErrorContext.hpp"
#include "PlayerDraw.hpp"
#include "PlayerMovement.hpp"

#include <string.h>

const char *g_PlayerAnmPaths[] = {"pl00.anm", "pl01.anm", "pl02.anm"};
const char *g_PlayerShotPaths[] = {
    "pl00a.sht", "pl00b.sht", "pl01a.sht", "pl01b.sht", "pl02a.sht", "pl02b.sht"
};
float g_PlayerMoveSpeed[] = {2.0f, 3.5f, 3.0f};
float g_PlayerCollectionSize[] = {60.0f, 70.0f, 60.0f};
float g_PlayerAttractionSize[] = {100.0f, 118.0f, 100.0f};
float g_PlayerFocusSpeed[] = {5.0f, 7.0f, 6.0f};

// CP932: 自機データが見つかりません。データが壊れています
extern const char g_PlayerInitError[] =
    "\x8e\xa9\x8b\x40\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2"
    "\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b"
    "\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n";

namespace {
struct PlayerShotSettings {
    unsigned int headerWord;
    float moveSpeed, focusSpeed, collectionSize;
    float movementSpeeds[4];
    int powerLevelCount, powerPerLevel;
};

static_assert(offsetof(PlayerShotSettings, powerLevelCount) == 0x20 &&
    offsetof(PlayerShotSettings, movementSpeeds) == 0x10, "shot header offsets");
static_assert(offsetof(th128::PlayerUpdateState, optionData) == 0xF7C &&
    offsetof(th128::PlayerUpdateState, halfSecondaryMin) == 0x43934,
    "player initialization view");
static_assert(offsetof(th128::PlayerOptionGameState, shotType) ==
    offsetof(th128::PlayerOptionGameState, character) + sizeof(int), "shot selection words");

inline PlayerShotSettings *ShotSettings(th128::PlayerUpdateState *player) {
    return reinterpret_cast<PlayerShotSettings *>(player->optionData);
}

inline ZunVec3 LowerBound(const ZunVec3 &center, const ZunVec3 &extent) {
    const ZunVec3 bound = {center.x - extent.x, center.y - extent.y, center.z - extent.z};
    return bound;
}

inline ZunVec3 UpperBound(const ZunVec3 &center, const ZunVec3 &extent) {
    const ZunVec3 bound = {extent.x + center.x, center.y + extent.y, center.z + extent.z};
    return bound;
}

inline int PlayerCharacter() {
    int character;
    const unsigned char *const state = reinterpret_cast<const unsigned char *>(&th128::g_PlayerOptionGame);
    memcpy(&character, state + offsetof(th128::PlayerOptionGameState, character), sizeof(character));
    return character;
}

inline void SetPlayerBounds(ZunVec3 &minimum, ZunVec3 &maximum,
    const ZunVec3 &center, const ZunVec3 &extent) {
    minimum = LowerBound(center, extent);
    maximum = UpperBound(center, extent);
}

__forceinline void SetPlayerSquareExtent(ZunVec3 &extent, float width)
{
    const float radius = (float)(width * 0.5);
    extent.x = extent.y = radius;
    extent.z = 5.0f;
}

inline void InitializePlayerIdleVm(AnmResource *resource, AnmVm *vm) {
    vm->ResetForReuse();
    vm->unknown4CC[4] = 16;
    vm->unknown4CC[5] = 16;
    resource->BindVmScript(vm, 0);
}

inline void InitializeShotClock(ZunTimer &timer, int tick)
{
    timer.Initialize();
    timer.current = tick;
    timer.previous = tick - 1;
    timer.currentF = (float)tick;
}

inline void SetPlayerProtection(ZunTimer &timer, int duration) {
    timer.Initialize();
    timer.current = duration;
    timer.currentF = (float)duration;
    timer.previous = duration - 1;
}

inline int ReadPlayerShotWord(const th128::PlayerUpdateState *player, size_t field) {
    const unsigned char *const shot = reinterpret_cast<const unsigned char *>(player->optionData);
    int value;
    memcpy(&value, shot + field, sizeof(value));
    return value;
}

__forceinline int ReportResourcesUnavailable() {
    g_GameErrorContext.Log(g_PlayerInitError);
    return -1;
}
}

int __stdcall EbaInitPlayer(EbaPlayerObj *object) {
    using namespace th128;
    PlayerUpdateState *player = reinterpret_cast<PlayerUpdateState *>(object);
    player->resource = static_cast<PlayerOptionResource *>(
        AnmManager::PreloadAnm(7, g_PlayerAnmPaths[PlayerCharacter()]));
    if (player->resource == 0) {
        return ReportResourcesUnavailable();
    }
    if (void *const saved = g_EbfSavedBuf) {
        player->optionData = static_cast<PlayerOptionPositionData *>(saved);
        g_EbfSavedBuf = 0;
    } else {
        // Read the neighboring character and shot type words from the run state.
        int selection[2];
        const unsigned char *const settings = reinterpret_cast<const unsigned char *>(&g_PlayerOptionGame);
        memcpy(selection, settings + offsetof(PlayerOptionGameState, character), sizeof(selection));
        const char *const path = g_PlayerShotPaths[selection[0] * 2 + selection[1]];
        if (reinterpret_cast<CbbStageLoader *>(object)->Load(path) != 0)
            return ReportResourcesUnavailable();
    }

    player->calcElement = g_Chain->CreateAndRegisterCalc(PlayerUpdateCallback, player, 0x11);
    player->drawElement = g_Chain->CreateAndRegisterDraw(PlayerDrawCallback, player, 0x19);
    InitializePlayerIdleVm(player->resource, &player->vms[0]);
    InitializePlayerIdleVm(player->resource, &player->vms[1]);

    player->position.x = 0.0f;
    player->position.y = 400.0f;
    player->fixedPosition.x = 0;
    player->fixedPosition.y = 400 * 128;
    PlayerShotSettings *shot = ShotSettings(player);
    PlayerMovementData &movement = PlayerMovement(*player);
    movement.straightSpeed = (int)(shot->movementSpeeds[0] * 128.0);
    movement.focusedSpeed = (int)(shot->movementSpeeds[1] * 128.0);
    movement.diagonalSpeed = (int)(shot->movementSpeeds[2] * 128.0);
    movement.focusedDiagonalSpeed = (int)(shot->movementSpeeds[3] * 128.0);
    const int initialPower = 100;
    unsigned char *const shotBytes = reinterpret_cast<unsigned char *>(shot);
    memcpy(shotBytes + offsetof(PlayerShotSettings, powerPerLevel), &initialPower, sizeof(initialPower));
    const int powerPerLevel = ReadPlayerShotWord(player, offsetof(PlayerShotSettings, powerPerLevel));
    g_PlayerOptionGame.rankThreshold74 =
        powerPerLevel * ReadPlayerShotWord(player, offsetof(PlayerShotSettings, powerLevelCount));
    g_PlayerOptionGame.powerDivisor78 = ReadPlayerShotWord(player, offsetof(PlayerShotSettings, powerPerLevel));

    InitializeShotClock(player->chargeTimer, -1);
    InitializeShotClock(player->cooldown, 0);

    const int &character = g_PlayerOptionGame.character;
    ShotSettings(player)->moveSpeed = g_PlayerMoveSpeed[character];
    ShotSettings(player)->collectionSize = g_PlayerCollectionSize[character];
    ShotSettings(player)->focusSpeed = g_PlayerFocusSpeed[character];
    SetPlayerSquareExtent(player->primaryExtent, ShotSettings(player)->moveSpeed);
    player->secondaryExtent.x = player->secondaryExtent.y =
        (float)(g_PlayerCollectionSize[PlayerCharacter()] * 0.5);
    player->secondaryExtent.z = 5.0f;
    player->tertiaryExtent.x = player->tertiaryExtent.y =
        (float)(g_PlayerAttractionSize[character] * 0.5);
    player->tertiaryExtent.z = 5.0f;

    SetPlayerBounds(player->primaryMin, player->primaryMax, player->position, player->primaryExtent);
    SetPlayerBounds(player->halfSecondaryMin, player->halfSecondaryMax, player->position, player->secondaryExtent);
    SetPlayerBounds(player->tertiaryMin, player->tertiaryMax, player->position, player->tertiaryExtent);
    SetPlayerBounds(player->secondaryMin, player->secondaryMax, player->position, player->tertiaryExtent);

    player->stateTimer.Initialize();
    player->stateTimer.currentF = 0.0f;
    player->stateTimer.current = 0;
    player->stateTimer.previous = -1;
    SetPlayerProtection(player->protection, 120);
    player->previousOptionCount = 0;
    player->speed = 1.0f;
    PlayerOptionBlendPercent(*player) = 30;
    return 0;
}
