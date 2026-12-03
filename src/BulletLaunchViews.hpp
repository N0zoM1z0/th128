#pragma once
#include "BulletPoolFrame.hpp"
#include "EnemyExtension.hpp"

namespace th128 {

struct EnemyExtensionBullets;
extern EnemyExtensionBullets *g_EnemyBulletManager;

struct BulletLaunchType {
    int mainScript;
    unsigned char unknown04[0x0C];
    int colorSprites[0x3D];
    float hitboxRadius, shapeScale;
    int layer, spriteMode;
    unsigned char unknown114[8];
    int shadowScript;
};
typedef char BulletLaunchTypeSize[sizeof(BulletLaunchType) == 0x120 ? 1 : -1];
extern BulletLaunchType g_BulletLaunchTypes[];
extern int g_BulletLaunchSpriteByColor[];

struct BulletLaunchIdentity {
    BulletLaunchType *info;
    short type, color;
};

// Shared target XY-only polar boundary at 0x0040D110.
struct BulletPolarVelocity {
    float x, y;
    void SetPolar(float angle, float radius);
};

void BindPreparedBulletAnimation(AnmResource *resource, int scriptIndex, AnmVm *vm);
int ShootEnemyVolley(EnemyShooter *shooter);

} // namespace th128
