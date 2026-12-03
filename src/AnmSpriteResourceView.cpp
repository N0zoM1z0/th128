#include "AnmSpriteResourceView.hpp"

namespace th128 {
static inline void SetIdentity(D3DMATRIX *m) {
    m->_12 = m->_13 = m->_14 =
    m->_21 = m->_23 = m->_24 =
    m->_31 = m->_32 = m->_34 =
    m->_41 = m->_42 = m->_43 = 0.0f;
    m->_11 = m->_22 = m->_33 = m->_44 = 1.0f;
}

int AnmSpriteResourceView::SetSprite(Zc8AnmVm *vm, int spriteId) {
    if (data108 == 0 || flag124 != 0) {
        return -1;
    }
    vm->spriteId = (short)spriteId;
    vm->sprite = &sprites[spriteId];

    vm->uv84 = vm->uv94 = vm->sprite->u0;
    vm->uv8c = vm->uv9c = vm->sprite->u1;
    vm->uv88 = vm->uv90 = vm->sprite->v0;
    vm->uv98 = vm->uvA0 = vm->sprite->v1;

    vm->spriteW = vm->sprite->w;
    vm->spriteH = vm->sprite->h;

    SetIdentity(&vm->mat1);
    SetIdentity(&vm->mat3);

    vm->mat1._11 = (float)(vm->spriteW * (1.0 / 256.0));
    vm->mat1._22 = (float)(vm->spriteH * (1.0 / 256.0));
    vm->mat3._11 = (vm->spriteW / vm->sprite->texW) * vm->sprite->uvScaleX;
    vm->mat3._22 = (vm->spriteH / vm->sprite->texH) * vm->sprite->uvScaleY;
    vm->mat2 = vm->mat1;
    return 0;
}

}
