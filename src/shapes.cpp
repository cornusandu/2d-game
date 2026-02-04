#include "../include/render/shapes.hpp"
#include "../include/render/render.hpp"

#define EMIT(x) emit_vertex(this->vertices[0])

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

void apply_transform(Transform&) {
    
}
