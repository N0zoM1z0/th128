#include "PlayerGraze.hpp"
#include "EnemyDeath.hpp"
#include "CardActivityViews.hpp"
#include "OpusWave09.hpp"
#include "SoundManager.hpp"
#include "GameThreadStartup.hpp"

namespace th128 {
void RegisterPlayerGraze(const CoreFloat3 *position) {
    // The startup/replay view locates graze at +0x80 and ice gauge at +0xAC.
    StartupGameState &game = *reinterpret_cast<StartupGameState *>(&g_Ow9Game);
    if (game.field080 < 99999999) ++game.field080;
    const int oldGauge = game.field0AC;
    game.field0AC += 100;
    if (game.field0AC > 10000) game.field0AC = 10000;
    if (oldGauge < 10000 && game.field0AC >= 10000)
        g_SoundManager.PlaySfx(0x4A);
    if (oldGauge < 3000 && game.field0AC >= 3000)
        g_SoundManager.PlaySfx(0x49);
    reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource)->Create(
        23, 175, position);
    g_SoundManager.PlaySfxWithPan(0x2C, position->x);
}
}
