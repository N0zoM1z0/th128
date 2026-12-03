#include "AsciiStartup.hpp"
#include "AsciiChainCallbacks.hpp"
#include "AnmManager.hpp"
#include "GameErrorContext.hpp"
#include "AnmSpriteResourceView.hpp"

namespace th128 {
int AsciiStartup::Initialize()
{
    resource = AnmManager::PreloadAnm(2, "ascii.anm");
    if (resource == 0) {
        g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }

    ChainElem *c = new ChainElem();
    c->SetCallback(CalcAsciiPopups);
    c->arg = this;
    c->flags = (c->flags & ~2u) | 1u;
    g_Chain->RegisterCalc(c, 4);
    calc = c;

    ChainElem *d0 = new ChainElem();
    d0->SetCallback(DrawAsciiLayer0);
    d0->arg = this;
    d0->flags = (d0->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(d0, 0x4a);
    draw0 = d0;

    ChainElem *d1 = new ChainElem();
    d1->SetCallback(DrawAsciiLayer1);
    d1->arg = this;
    d1->flags = (d1->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(d1, 0x2f);
    draw1 = d1;

    ChainElem *d2 = new ChainElem();
    d2->SetCallback(DrawAsciiLayer2);
    d2->arg = this;
    d2->flags = (d2->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(d2, 0x37);
    draw2 = d2;

    AnmResource *res = resource;
    AnmVm *vm = &first;
    vm->ResetForReuse();
    vm->resource = res;
    reinterpret_cast<AnmSpriteResourceView *>(res)->SetSprite(reinterpret_cast<Zc8AnmVm *>(vm), 0);

    AnmVm *secondVm = &second;
    AnmResource *secondRes = resource;
    secondVm->ResetForReuse();
    secondVm->resource = secondRes;
    reinterpret_cast<AnmSpriteResourceView *>(secondRes)->SetSprite(reinterpret_cast<Zc8AnmVm *>(secondVm), 0x62);
    return 0;
}
}
