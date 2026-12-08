#include "TinyMembers.hpp"

namespace th128 {
TinyObject41F770::TinyObject41F770() {}
TinyObject456A20::TinyObject456A20() {}
TinyObject463720::TinyObject463720() {}
TinyObject463730::TinyObject463730() {}
TinyObject463740::TinyObject463740() {}
TinyObject464220::TinyObject464220() {}
TinyObject464230::TinyObject464230() {}

int TinyReturnZero40B7C0() { return 0; }
int TinyReturnOne40DD40() { return 1; }

int TinyWord459090::Get() { return value; }
int TinyField459110::Get() { return value; }
int TinyField4630C0::Get() { return value; }
float TinyFloat4630D0::Get() { return value; }
float TinyFloat4630E0::Get() { return value; }
void TinyCell453950::Set(int v) { value = v; }

void TinyCursorUp(MenuCursor *cursor) { cursor->Move(-1); }
void TinyCursorDown(MenuCursor *cursor) { cursor->Move(1); }

TinyRecord429BE0 &TinyRecord429BE0::operator=(const TinyRecord429BE0 &other)
{
    data = other.data;
    return *this;
}

TinyRecord429C30 &TinyRecord429C30::operator=(const TinyRecord429C30 &other)
{
    data = other.data;
    return *this;
}
}
