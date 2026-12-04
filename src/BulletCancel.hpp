#pragma once

struct CoreFloat3;

namespace th128 {

int __stdcall CancelEnemyBulletsInCircle(const CoreFloat3 *center, float radius);
int __stdcall CancelEnemyBulletsInCirclePeer(const CoreFloat3 *center, float radius);
int __stdcall CancelEnemyBulletsInRotatedBox(const CoreFloat3 *center, const CoreFloat3 *size, float angle);

} // namespace th128
