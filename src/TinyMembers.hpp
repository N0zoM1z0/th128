#pragma once

// Small out-of-line members kept by /OPT:NOREF without a remaining caller.
// Names describe the operation; the owning classes are not yet identified.
namespace th128 {
struct TinyObject41F770 { TinyObject41F770(); };
struct TinyObject456A20 { TinyObject456A20(); };
struct TinyObject463720 { TinyObject463720(); };
struct TinyObject463730 { TinyObject463730(); };
struct TinyObject463740 { TinyObject463740(); };
struct TinyObject464220 { TinyObject464220(); };
struct TinyObject464230 { TinyObject464230(); };

int TinyReturnZero40B7C0();
int TinyReturnOne40DD40();

struct TinyWord459090 { int value; int Get(); };
struct TinyField459110 { unsigned char pad[0x90]; int value; int Get(); };
struct TinyField4630C0 { unsigned char pad[0x3F4]; int value; int Get(); };
struct TinyFloat4630D0 { unsigned char pad[0x44]; float value; float Get(); };
struct TinyFloat4630E0 { unsigned char pad[0x40]; float value; float Get(); };
struct TinyCell453950 { int value; void Set(int v); };
}
