#pragma once

struct AnmManager;

namespace th128 {
// Untextured quads in screen space with a caller-supplied depth.
namespace AnmDrawStrip {
// A rectangle centred on (x, y). 0x00462300, unreferenced.
int __stdcall CentredRectangle(AnmManager *manager, float x, float y, float z,
    float width, float height, float angle, unsigned int color);
// A rectangle that starts at (x, y) and runs `length` along the angle. 0x00462500
int __stdcall CornerRectangle(float x, float y, float z, float length, float width,
    float angle, unsigned int color);
}
}
