#include "OpusWave11.hpp"

namespace th128 {

int __fastcall Ow11FadeCalc(void *arg) {
    SfwScreenEffect *e = (SfwScreenEffect *)arg;
    if (g_SfwPaused != 0) {
        return 7;
    }
    int duration = e->duration1c;
    if (duration != 0) {
        e->alpha18 = (int)(255.0 - e->timer.currentF * 255.0 / duration);
        if (e->alpha18 < 0) {
            e->alpha18 = 0;
        }
    }
    if (e->timer.current >= duration) {
        return 7;
    }
    e->timer.Increment();
    return 1;
}

int __fastcall Ow11FadeDrawPlayfield(void *arg) {
    SfwScreenEffect *e = (SfwScreenEffect *)arg;
    SfwRectF r;
    r.left = 128.0f;
    r.top = 16.0f;
    r.right = 512.0f;
    r.bottom = 464.0f;
    SfwDrawSolidRect(&r, ((DWORD)e->alpha18 << 24) | (DWORD)e->param20);
    return 1;
}

int __fastcall Ow11RectDrawPlayfield(void *arg) {
    SfwScreenEffect *e = (SfwScreenEffect *)arg;
    SfwRectF r;
    r.left = 128.0f;
    r.top = 16.0f;
    r.right = 512.0f;
    r.bottom = 464.0f;
    SfwDrawSolidRect(&r, ((DWORD)e->param24 & 0xFFFFFF) | ((DWORD)e->alpha18 << 24));
    return 1;
}

int __fastcall Ow11FadeDrawScreen(void *arg) {
    SfwScreenEffect *e = (SfwScreenEffect *)arg;
    SfwRectF r;
    r.left = 0.0f;
    r.top = 0.0f;
    r.right = 640.0f;
    r.bottom = 480.0f;
    SfwDrawSolidRect(&r, ((DWORD)e->alpha18 << 24) | (DWORD)e->param20);
    return 1;
}

int __fastcall Ow11FadeDrawInner(void *arg) {
    SfwScreenEffect *e = (SfwScreenEffect *)arg;
    SfwRectF r;
    r.left = 32.0f;
    r.top = 16.0f;
    r.right = 416.0f;
    r.bottom = 464.0f;
    SfwDrawSolidRect(&r, ((DWORD)e->alpha18 << 24) | (DWORD)e->param20);
    return 1;
}

} // namespace th128
