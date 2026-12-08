// Exercise each member on independent runtime objects and values.
#include "../src/TinyMembers.hpp"
#include <new>
using namespace th128;
extern "C" int __stdcall TinyMembersProbe(void **p, int v, float *out)
{
    int r = (int)new TinyObject41F770[v] + (int)new TinyObject456A20[v]
          + (int)new TinyObject463720[v] + (int)new TinyObject463730[v]
          + (int)new TinyObject463740[v] + (int)new TinyObject464220[v]
          + (int)new TinyObject464230[v];
    r += TinyReturnZero40B7C0() + TinyReturnOne40DD40();
    r += ((TinyWord459090 *)p[7])->Get() + ((TinyField459110 *)p[8])->Get()
       + ((TinyField4630C0 *)p[9])->Get();
    out[0] = ((TinyFloat4630D0 *)p[10])->Get();
    out[1] = ((TinyFloat4630E0 *)p[11])->Get();
    ((TinyCell453950 *)p[12])->Set(v);
    ((TinyCell453950 *)p[13])->Set(r);
    TinyCursorUp((MenuCursor *)p[14]);
    TinyCursorDown((MenuCursor *)p[15]);
    ((MenuCursor *)p[16])->Move(v);
    *(TinyRecord429BE0 *)p[17] = *(TinyRecord429BE0 *)p[18];
    *(TinyRecord429C30 *)p[19] = *(TinyRecord429C30 *)p[20];
    return r;
}
