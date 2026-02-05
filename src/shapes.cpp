#include "../include/render/shapes.hpp"
#include "../include/render/render.hpp"

#include <cmath>

#define EMIT(x) emit_vertex(this->vertices[x])

Triangle::Triangle() {
    this->vertices[0] = Vertex{.x = -3, .y = -3};
    this->vertices[1] = Vertex{.x = 3, .y = -3};
    this->vertices[2] = Vertex{.x = 0, .y = 0};
}

void Triangle::flush_to_buffer() {
    EMIT(0);
    EMIT(1);
    EMIT(2);
}

void Triangle::render() {
    this->flush_to_buffer();
    flush();
}

#include <cmath>
#include <cstddef>

inline void apply_transform(
    Vertex* vertices,
    std::size_t count,
    const Transform& t
) {
    const float c = std::cos(t.angle);
    const float s = std::sin(t.angle);

    for (std::size_t i = 0; i < count; ++i) {
        float x = vertices[i].x - t.px;
        float y = vertices[i].y - t.py;

        vertices[i].x = c * x - s * y + t.px + t.tx;
        vertices[i].y = s * x + c * y + t.py + t.ty;
    }
}

void Triangle::apply_transform(const Transform& t) {
    ::apply_transform(this->vertices, 3, t);
}