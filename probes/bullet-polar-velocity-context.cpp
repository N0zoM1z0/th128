// Non-runnable linked context retaining both real calls in the launch owner.
#include "BulletLaunchViews.hpp"

namespace th128 {
int __stdcall ShootSingleEnemyBullet(EnemyExtensionBullets *manager, EnemyShooter *shooter,
    int way, int layer, float aim);
}

extern "C" int __stdcall BulletPolarVelocityProbe(th128::EnemyExtensionBullets *manager,
    th128::EnemyShooter *shooter, int way, int layer, float aim)
{
    return th128::ShootSingleEnemyBullet(manager, shooter, way, layer, aim);
}
