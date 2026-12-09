#pragma once

// The vertex position is its own 12-byte vector: the effect-10 start code
// also polar-sets a standalone UV position of this type (frame 0x2C).
struct AnmVmEffect10Position
{
    float x;
    float y;
    float z;

    void SetPolar(float angle, float radius);
    void SetPolarForUpdate(float angle, float radius);
};

struct AnmVmEffect10Vertex : AnmVmEffect10Position
{
    float reciprocalW;
    unsigned int color;
    float u;
    float v;
};
typedef char AnmVmEffect10VertexSize[
    (sizeof(AnmVmEffect10Vertex) == 0x1C) ? 1 : -1
];
