#pragma once

struct CoreFloat3;

namespace th128 {

int __stdcall CancelEnemyBulletsInRotatedBox(const CoreFloat3 *center, const CoreFloat3 *size, float angle);

} // namespace th128
