#pragma once

#include <vector>
#include <cstring>
#include <cstddef>

struct Vertex
{
    float x, y;          // position
    float r, g, b, a;    // color
};

extern void init_renderer(void);
extern void emit_vertex(const Vertex& v);
extern void flush(void);

