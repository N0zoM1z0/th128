#include "AsciiInfCore.hpp"
#include "AsciiInfHelpers.hpp"
#include "AnmDraw.hpp"
#include "AnmVmView.hpp"
#include "AnmManager.hpp"
namespace {
struct GlyphSpriteView {
    unsigned char unknown000[0x34];
    float width, height;
    unsigned char unknown03C[0x0C];
};
struct GlyphArchiveView {
    unsigned char unknown000[0x118];
    GlyphSpriteView *sprites;
};
struct GlyphVmView {
    unsigned char unknown000[0x40];
    float scaleX, scaleY, scale2X, scale2Y;
    unsigned char unknown050[0x10];
    float sizeX, sizeY;
    unsigned char unknown068[0x388];
    unsigned int color;
    unsigned char unknown3F4[0x34];
    GlyphSpriteView *sprite;
    unsigned char unknown42C[0x2C];
    AsciiVec3 pos;
    unsigned char unknown464[0x4C];
    unsigned int flags, flags2;

    void SetScale(float x, float y) { scaleX = x; scaleY = y; }
    void SetScale2X(float x) { flags |= 8U; scale2X = x; }
    void SetScale2Y(float y) { flags |= 8U; scale2Y = y; }
    void SetSize(float x, float y) { sizeX = x; sizeY = y; flags |= 8U; }
};
struct GlyphTextView {
    char text[0x100];
    int id;
    AsciiVec3 pos;
    unsigned int color, color2, color3;
    float scaleX, scaleY;
    unsigned int unknown124[2];
    int fontId, shadow;
    unsigned int unknown134[2];
    int alignH, alignV;
    int unknown144, delay, unknown14C;
    int timerPrevious, timerCurrent;
};
struct GlyphOwnerView {
    unsigned char unknown000[0x14];
    GlyphVmView vm;
    unsigned char unknown4CC[0x1C3C0];
    int defaultSpacing;
    int unknown1C890;
    GlyphArchiveView *anm;
};
typedef char GlyphSpriteStride[(sizeof(GlyphSpriteView) == 0x48) ? 1 : -1];
typedef char GlyphVmPosition[(offsetof(GlyphVmView, pos) == 0x458) ? 1 : -1];
typedef char GlyphFontOffset[(offsetof(GlyphTextView, fontId) == 0x12C) ? 1 : -1];
typedef char GlyphOwnerArchive[(offsetof(GlyphOwnerView, anm) == 0x1C894) ? 1 : -1];
}

void AsciiInfCore::DrawEntry(AsciiPopupEntry *entry) {
    GlyphOwnerView *self = reinterpret_cast<GlyphOwnerView *>(this);
    GlyphTextView *str = reinterpret_cast<GlyphTextView *>(entry);

    if (str->delay != 0 && str->timerCurrent < str->delay) {
        return;
    }

    self->vm.flags = (self->vm.flags & 0xFF5FFFFFU) | 0x500001U;

    AsciiVec3 pos = str->pos;
    self->vm.SetScale(str->scaleX, str->scaleY);
    self->vm.SetScale2X(1.0f);
    self->vm.SetScale2Y(1.0f);

    float spacing;
    float lineHeight;
    switch (str->fontId) {
    case 1:
        self->vm.flags2 &= ~4U;
        spacing = 7.0f;
        lineHeight = 9.0f;
        break;
    case 2:
        self->vm.flags2 &= ~4U;
        spacing = 7.0f;
        lineHeight = 10.0f;
        break;
    case 3:
        self->vm.flags2 |= 4U;
        spacing = 7.0f;
        lineHeight = 10.0f;
        break;
    case 4:
        self->vm.flags2 &= ~4U;
        spacing = 14.0f;
        lineHeight = 16.0f;
        break;
    case 5:
        self->vm.flags2 |= 4U;
        spacing = 14.0f;
        lineHeight = 16.0f;
        break;
    case 6:
        self->vm.flags2 &= ~4U;
        spacing = 9.0f;
        lineHeight = 10.0f;
        break;
    case 7:
        self->vm.flags2 |= 4U;
        spacing = 9.0f;
        lineHeight = 10.0f;
        break;
    case 8:
        self->vm.flags2 &= ~4U;
        spacing = 8.0f;
        lineHeight = 10.0f;
        break;
    case 9:
        self->vm.flags2 |= 4U;
        spacing = 8.0f;
        lineHeight = 10.0f;
        break;
    case 10:
        self->vm.flags2 &= ~4U;
        spacing = 20.0f;
        lineHeight = 20.0f;
        break;
    case 11:
        self->vm.flags2 |= 4U;
        spacing = 20.0f;
        lineHeight = 20.0f;
        break;
    default:
        if (str->scaleX != 1.0f) {
            self->vm.flags2 |= 4U;
        } else {
            self->vm.flags2 &= ~4U;
        }
        spacing = (float)self->defaultSpacing;
        lineHeight = 14.0f;
        break;
    }

    switch (str->alignH) {
    case 0:
        pos.x = (float)(pos.x - AsciiMeasureStringWidth(str->text, str->fontId, spacing) * str->scaleX * 0.5);
        break;
    case 2:
        pos.x = (float)(pos.x - AsciiMeasureStringWidth(str->text, str->fontId, spacing) * str->scaleX);
        break;
    }

    switch (str->alignV) {
    case 0:
        pos.y = (float)(pos.y - str->scaleY * (double)lineHeight * 0.5);
        break;
    case 2:
        pos.y = (float)(pos.y - str->scaleY * (double)lineHeight);
        break;
    }

    float step = str->scaleX * spacing;
    unsigned char *p = (unsigned char *)str->text;
    self->vm.pos = pos;

    for (; *p != 0; ++p) {
        if (*p == '\n') {
            self->vm.pos.y = (float)(self->vm.pos.y + str->scaleY * (double)lineHeight);
            self->vm.pos.x = str->pos.x;
            continue;
        }
        if (*p == ' ') {
            self->vm.pos.x += step;
            continue;
        }

        switch (str->fontId) {
        case 0:
            reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p - 0x20]));
            break;
        case 1:
            reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p + 0x42]));
            break;
        case 2:
        case 3:
            step = (float)(str->scaleX * 7.0);
            if (*p == '/') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xED]));
            } else if (*p == ':') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xEE]));
            } else if (*p == '-') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xEF]));
            } else if (*p == '*') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xF0]));
            } else if (*p == '%') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xF1]));
            } else if (*p == '$') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x133]));
            } else if (*p == '.') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xF2]));
                step = (float)(str->scaleX * 4.0);
            } else {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p + 0xB3]));
            }
            break;
        case 4:
        case 5:
            step = (float)(str->scaleX * 14.0);
            self->vm.pos.y = pos.y;
            if (*p == ',') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xFD]));
                self->vm.pos.y = (float)(pos.y + 3.0);
                step = (float)(str->scaleX * 6.0);
            } else if (*p == '.') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xFE]));
            } else if (*p == '%') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0xFF]));
            } else if (*p == 's') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x100]));
            } else if (*p == '*') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x100]));
            } else {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p + 0xC3]));
            }
            break;
        case 6:
        case 7:
            step = (float)(str->scaleX * 9.0);
            if (*p == '.') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x10C]));
                step = (float)(str->scaleX * 4.0);
            } else if (*p == '%') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x10D]));
            } else if (*p == '*') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x10E]));
            } else if (*p == '+') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x10F]));
            } else if (*p == '/') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x110]));
            } else if (*p == '(') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x111]));
            } else if (*p == ')') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x112]));
            } else {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p + 0xD2]));
            }
            break;
        case 8:
        case 9:
            step = (float)(str->scaleX * 8.0);
            if (*p == 'E') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x11D]));
                step = (float)(str->scaleX * 14.0);
            } else if (*p == 'A') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x11E]));
                step = (float)(str->scaleX * 14.0);
            } else if (*p == '/') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x11F]));
                step = (float)(str->scaleX * 6.0);
            } else if (*p == '-') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x120]));
            } else if (*p == ':') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x121]));
                step = (float)(str->scaleX * 6.0);
            } else if (*p == '.') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x122]));
                step = (float)(str->scaleX * 6.0);
            } else {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p + 0xE3]));
            }
            break;
        case 10:
        case 11:
            step = (float)(str->scaleX * 20.0);
            if (*p == '.') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x12D]));
                step = (float)(str->scaleX * 8.0);
            } else if (*p == '%') {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[0x12E]));
            } else {
                reinterpret_cast<AsciiAnmVmMini *>(&self->vm)->BindSprite(reinterpret_cast<AsciiSpriteMini *>(&self->anm->sprites[*p + 0xF3]));
            }
            break;
        }

        self->vm.SetSize(self->vm.sprite->height, self->vm.sprite->width);

        if (str->shadow != 0) {
            self->vm.color = str->color & 0xFF000000U;
            ((unsigned char *)&self->vm.color)[3] = (unsigned char)(str->color >> 25);
            self->vm.pos.x = (float)(self->vm.pos.x + 2.0);
            self->vm.pos.y = (float)(self->vm.pos.y + 2.0);
            BuildAnmVmViewCornersMode0(reinterpret_cast<const AnmVm *>(&self->vm), &g_AnmSpriteVertices[0].x, &g_AnmSpriteVertices[1].x, &g_AnmSpriteVertices[2].x, &g_AnmSpriteVertices[3].x);
            AnmDrawLeaf::SubmitSprite(g_AnmManager, reinterpret_cast<AnmVm *>(&self->vm), 1);
            self->vm.pos.x = (float)(self->vm.pos.x - 2.0);
            self->vm.pos.y = (float)(self->vm.pos.y - 2.0);
        }

        self->vm.color = str->color;
        BuildAnmVmViewCornersMode0(reinterpret_cast<const AnmVm *>(&self->vm), &g_AnmSpriteVertices[0].x, &g_AnmSpriteVertices[1].x, &g_AnmSpriteVertices[2].x, &g_AnmSpriteVertices[3].x);
        AnmDrawLeaf::SubmitSprite(g_AnmManager, reinterpret_cast<AnmVm *>(&self->vm), 1);
        self->vm.pos.x += step;
    }
}
