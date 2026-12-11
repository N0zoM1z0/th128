#include "EhBatchA.hpp"
#include "EhBatchF.hpp"
#include "CleanBatchB.hpp"
#include "Chain.hpp"
#include "GameErrorContext.hpp"
#include "ItemLaserHelpers.hpp"
#include "PlayerDraw.hpp"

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
    float movementBounds[4];
    int powerLevelCount, powerPerLevel;
};

struct PlayerMovementBounds {
    int left, top, right, bottom;
};

static_assert(offsetof(PlayerShotSettings, powerLevelCount) == 0x20 &&
    offsetof(PlayerShotSettings, movementBounds) == 0x10, "shot header offsets");
static_assert(offsetof(th128::PlayerUpdateState, optionData) == 0xF7C &&
    offsetof(th128::PlayerUpdateState, unknownEE0) == 0xEE0 &&
    offsetof(th128::PlayerUpdateState, halfSecondaryMin) == 0x43934,
    "player initialization view");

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
}

int __stdcall EbaInitPlayer(EbaPlayerObj *object) {
    using namespace th128;
    PlayerUpdateState *player = reinterpret_cast<PlayerUpdateState *>(object);
    player->resource = static_cast<PlayerOptionResource *>(
        AnmManager::PreloadAnm(7, g_PlayerAnmPaths[g_PlayerOptionGame.character]));
    if (player->resource == 0) {
    LoadFailed:
        g_GameErrorContext.Log(g_PlayerInitError);
        return -1;
    }
    if (g_EbfSavedBuf != 0) {
        player->optionData = static_cast<PlayerOptionPositionData *>(g_EbfSavedBuf);
        g_EbfSavedBuf = 0;
    } else if (reinterpret_cast<CbbStageLoader *>(player)->Load(
        g_PlayerShotPaths[2 * g_PlayerOptionGame.character + g_PlayerOptionGame.shotType]) != 0) {
        goto LoadFailed;
    }

    player->calcElement = g_Chain->CreateAndRegisterCalc(PlayerUpdateCallback, player, 0x11);
    player->drawElement = g_Chain->CreateAndRegisterDraw(PlayerDrawCallback, player, 0x19);
    AnmResource *resource = player->resource;
    player->vms[0].ResetForReuse();
    player->vms[0].unknown4CC[4] = 16;
    player->vms[0].unknown4CC[5] = 16;
    resource->BindVmScript(&player->vms[0], 0);
    resource = player->resource;
    player->vms[1].ResetForReuse();
    player->vms[1].unknown4CC[4] = 16;
    player->vms[1].unknown4CC[5] = 16;
    resource->BindVmScript(&player->vms[1], 0);

    player->position.x = 0.0f;
    player->position.y = 400.0f;
    player->fixedPosition.x = 0;
    player->fixedPosition.y = 400 * 128;
    PlayerShotSettings *shot = ShotSettings(player);
    PlayerMovementBounds &movement = *reinterpret_cast<PlayerMovementBounds *>(player->unknownEE0);
    movement.left = (int)(shot->movementBounds[0] * 128.0);
    movement.top = (int)(shot->movementBounds[1] * 128.0);
    movement.right = (int)(shot->movementBounds[2] * 128.0);
    movement.bottom = (int)(shot->movementBounds[3] * 128.0);
    shot->powerPerLevel = 100;
    g_Il4B4D34 = ShotSettings(player)->powerPerLevel * ShotSettings(player)->powerLevelCount;
    g_Il4B4D38 = ShotSettings(player)->powerPerLevel;

    player->chargeTimer.Initialize();
    player->chargeTimer.currentF = -1.0f;
    player->chargeTimer.current = -1;
    player->chargeTimer.previous = -2;
    player->cooldown.Initialize();
    player->cooldown.currentF = 0.0f;
    player->cooldown.current = 0;
    player->cooldown.previous = -1;

    ShotSettings(player)->moveSpeed = g_PlayerMoveSpeed[g_PlayerOptionGame.character];
    ShotSettings(player)->collectionSize = g_PlayerCollectionSize[g_PlayerOptionGame.character];
    ShotSettings(player)->focusSpeed = g_PlayerFocusSpeed[g_PlayerOptionGame.character];
    player->primaryExtent.x = player->primaryExtent.y = (float)(ShotSettings(player)->moveSpeed * 0.5);
    player->primaryExtent.z = 5.0f;
    player->secondaryExtent.x = player->secondaryExtent.y =
        (float)(g_PlayerCollectionSize[g_PlayerOptionGame.character] * 0.5);
    player->secondaryExtent.z = 5.0f;
    player->tertiaryExtent.x = player->tertiaryExtent.y =
        (float)(g_PlayerAttractionSize[g_PlayerOptionGame.character] * 0.5);
    player->tertiaryExtent.z = 5.0f;

    player->primaryMin = LowerBound(player->position, player->primaryExtent);
    player->primaryMax = UpperBound(player->position, player->primaryExtent);
    player->halfSecondaryMin = LowerBound(player->position, player->secondaryExtent);
    player->halfSecondaryMax = UpperBound(player->position, player->secondaryExtent);
    player->tertiaryMin = LowerBound(player->position, player->tertiaryExtent);
    player->tertiaryMax = UpperBound(player->position, player->tertiaryExtent);
    player->secondaryMin = LowerBound(player->position, player->tertiaryExtent);
    player->secondaryMax = UpperBound(player->position, player->tertiaryExtent);

    player->stateTimer.Initialize();
    player->stateTimer.currentF = 0.0f;
    player->stateTimer.current = 0;
    player->stateTimer.previous = -1;
    player->protection.Initialize();
    player->protection.current = 120;
    player->protection.currentF = 120.0f;
    player->protection.previous = 119;
    player->previousOptionCount = 0;
    player->speed = 1.0f;
    *reinterpret_cast<int *>(player->unknown4385C + 0x438D4 - 0x4385C) = 30;
    return 0;
}
