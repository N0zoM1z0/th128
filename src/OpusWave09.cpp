#include "OpusWave09.hpp"

namespace th128 {

void __stdcall Ow9AddIceGauge(int amount) {
    int old = g_Ow9Game.iceGauge;
    g_Ow9Game.iceGauge += amount;
    if (g_Ow9Game.iceGauge > 10000) {
        g_Ow9Game.iceGauge = 10000;
    }
    if (old < 10000 && g_Ow9Game.iceGauge >= 10000) {
        g_SoundManager.PlaySfx(0x4A);
    }
    if (old < 3000 && g_Ow9Game.iceGauge >= 3000) {
        g_SoundManager.PlaySfx(0x49);
    }
}

void Ow9PauseMenu::Resume() {
    if (g_Ow9Gameplay->isReplay == 0) {
        g_Ow9Game.resumeTime = Ow9GetElapsedSeconds();
    }
    g_Ow9Gameplay->flags &= ~0x10U;
    Ow9ResumeAllSoundBuffers();
    g_SoundManager.EnqueueBgmCommand(7, 0, "UnPause");
    g_Ow9TimeScale = savedTimeScale;
    if (g_Ow9Gui->panel != 0) {
        Oc1ShowGuiAnms(g_Ow9Gui->panel);
    }
    g_Ow9InputMode = savedInputMode;
}

int Ow9Bullet::WrapAround() {
    Ow9BulletSprite *spr = sprite;
    if (pos.IsOutOfBounds(spr->width, spr->height)) {
        unsigned int sides = wrapSides;
        if ((sides & 1) && pos.y < 0.0f) {
            pos.y += spr->height + 448.0;
        } else if ((sides & 2) && pos.y > 448.0) {
            pos.y -= 448.0 + spr->height;
        } else if ((sides & 4) && pos.x < -192.0f) {
            pos.x += spr->width + 384.0;
        } else if ((sides & 8) && pos.x > 192.0f) {
            pos.x -= spr->width + 384.0;
        } else {
            return 0;
        }
        wrapCount++;
        if (wrapSfx >= 0) {
            g_SoundManager.PlaySfx(wrapSfx);
        }
        if (wrapCount >= wrapLimit) {
            exFlags ^= 0x1000;
            return 1;
        }
    }
    return 0;
}

} // namespace th128
